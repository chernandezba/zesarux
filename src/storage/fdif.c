/*
    ZEsarUX  ZX Second-Emulator And Released for UniX
    Floppy disk interfaces: Kempston Disc Interface (KDI), MGT +D and DISCiPLE, Opus Discovery

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
*/

/*
    Interfaces de disquete basadas en un WD1770/WD1772 y una ROM de 8 KB paginada sobre la ROM del Spectrum.

               entrada  salida   comando/estado  pista  sector  datos  latch
        KDI A1   FD        D7         E5        E7      ED     EF    DF    bit 0 cara, bits 1-4 unidad (un bit cada una)
        KDI A6   BF        D7         A7        E7      AF     EF    DF    igual
        +D     IN E7    OUT E7        E3        EB      F3     FB    EF    bits 0-1 unidad (un bit cada una), 7 cara
        DISCiPLE IN BB  OUT BB        1B        5B      9B     DB    1F    bit 0 unidad, 1 cara, 2 densidad simple

    KDI: la placa A1 decodifica la linea de direcciones A1, y por eso sus puertos de paginado y de comando tambien
    alcanzan 7FFD en un 128K. La placa A6 usa la linea A6: intercambiando los dos bits, una direccion de la A6 se
    convierte en la equivalente de la A1.

    +D: ROM en 0000, 8 KB de RAM en 2000. Tambien entra al leer un opcode en 0008, 003A y 0066 (NMI: boton de
    snapshot). Las lineas de direcciones 0 y 7-15 no se decodifican.

    DISCiPLE: como la +D (opcodes en 0001, 0008, 0066, 028E); el puerto 7B intercambia ROM y RAM: IN pone la ROM en
    0000, OUT pone ahi la RAM. No emulado: red, joysticks Sinclair, boton de inhibicion.

    Opus Discovery: sin puertos. Entra justo despues de leer un opcode en 0008, 0048 o 1708 y sale despues de 1748.
    ROM en 0000, 2 KB de RAM en 2000, WD1770 en 2800-2803, PIA 6821 en 3000-3003 (puerto A: bits 0-1 unidad 2-1
    activos a nivel bajo, 4 cara, 5 densidad simple). DRQ esta conectado a la NMI: la ROM mueve cada byte en la
    rutina de la NMI. No emulado: puerto de joystick.

    Los puertos de impresora estan siempre listos e ignoran los datos. No hay discos de densidad simple en las
    unidades emuladas: con esa densidad seleccionada el chip no encuentra nada.

    El FDC trabaja sobre pistas MFM en bruto: 6250 celdas de byte por vuelta, 32 us cada una, con un indicador para
    las marcas de sincronismo A1/C2 (las que tienen un pulso de reloj omitido). Las imagenes se expanden a pistas en
    bruto al insertarlas y se reconstruyen al guardarlas, de modo que Write Track (FORMAT), la latencia de los
    sectores y Lost Data siguen las reglas del chip.
    El FDC se ejecuta de forma diferida: cada acceso procesa antes los bytes transcurridos.

    Imagenes: DSK/EDSK, MGT/IMG (sectores de 512 bytes, 1-10) y OPD (sectores desde 0, geometria en el sector de
    arranque). Una imagen en bruto que ya no cabe en su formato (otra geometria, sectores malos) se guarda como
    <nombre>.dsk.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "fdif.h"
#include "cpu.h"
#include "debug.h"
#include "utils.h"
#include "operaciones.h"
#include "screen.h"
#include "menu_items.h"
#include "ula.h"

//en operaciones.c, no en su cabecera
extern z80_byte get_kempston_value(void);

#ifdef USE_PTHREADS
#include <pthread.h>
//ZRCP y el menu se ejecutan en otros hilos, distintos al del core de CPU
static pthread_mutex_t fdif_mutex=PTHREAD_MUTEX_INITIALIZER;
#define FDIF_LOCK() pthread_mutex_lock(&fdif_mutex)
#define FDIF_UNLOCK() pthread_mutex_unlock(&fdif_mutex)
#else
#define FDIF_LOCK()
#define FDIF_UNLOCK()
#endif

#if defined(__APPLE__)
    #include <sys/syslimits.h>
#endif

#define FDIF_ROM_SIZE 8192
#define FDIF_RAM_SIZE 8192
#define OPUS_RAM_SIZE 2048

//DISCiPLE: tras un reset no puede entrar durante un rato, o el 128K no arrancaria. El tiempo es la estimacion de MAME
#define DISCIPLE_RESET_DELAY_US 10

#define FDIF_MAX_TRACKS 84
#define FDIF_TRACK_LEN 6250
#define FDIF_MAX_SECTORS 29

//Tiempos en picosegundos, para que ambos relojes de CPU tengan suficiente precision
#define FDIF_PS_MS 1000000000ULL
#define FDIF_PS_BYTE 32000000ULL
#define FDIF_PS_REV (FDIF_PS_BYTE*FDIF_TRACK_LEN)
#define FDIF_PS_T_48K 285714ULL
#define FDIF_PS_T_128K 281937ULL

#define FDIF_INDEX_BYTES 62
#define FDIF_SPINUP_REVS 6
#define FDIF_MOTOR_OFF_REVS 10
#define FDIF_RNF_REVS 5
//La marca de datos debe llegar en los 43 bytes siguientes al campo ID
#define FDIF_DAM_WINDOW 43
//La escritura empieza 22 bytes despues del campo ID
#define FDIF_WRITE_GAP 22

//Bits del registro de estado
#define ST_BUSY 0x01
#define ST_DRQ 0x02
#define ST_INDEX 0x02
#define ST_LOST 0x04
#define ST_TR00 0x04
#define ST_CRC 0x08
#define ST_RNF 0x10
#define ST_SPINUP 0x20
#define ST_DELETED 0x20
#define ST_WP 0x40
#define ST_MOTOR 0x80

const struct s_fdif_board fdif_boards[FDIF_TOTAL_BOARDS]={
    {"kdi-a1","KDI A1 (48K)","KDI ROM","kdi_a1.rom",4,{6,12,20,30},30,0},
    {"kdi-a6","KDI A6 (128K)","KDI ROM","kdi_a6.rom",4,{6,12,20,30},30,0},
    {"plusd","MGT +D","+D ROM","plusd.rom",2,{6,12,2,3},15,1},
    {"disciple","MGT DISCiPLE","DISCiPLE ROM","disciple.rom",2,{6,12,2,3},15,1},
    {"opus","Opus Discovery","Opus ROM","opus.rom",2,{6,12,20,30},30,0}
};

struct s_fdif_track {
    z80_byte data[FDIF_TRACK_LEN];
    z80_byte mark[FDIF_TRACK_LEN];
};

//Orden de las pistas en el archivo de imagen
enum image_format { IMG_DSK, IMG_SIDES_ALTERNATE, IMG_SIDE_AFTER_SIDE };

struct s_fdif_drive {
    char file_name[PATH_MAX];
    enum image_format format;
    //Solo para imagenes en bruto: geometria del archivo
    int raw_tracks;
    int raw_sides;
    int raw_sectors;
    int raw_first_sector;
    int raw_size_code;    //longitud del sector = 128<<codigo
    int inserted;
    int dirty;
    int write_protect;
    int head;    //posicion fisica de la cabeza, no cambia al cambiar de disco
    int tracks;
    int sides;
    struct s_fdif_track *track[FDIF_MAX_TRACKS][2];
};

enum fdif_phase {
    P_IDLE, P_SPINUP, P_SETTLE, P_STEP, P_ID, P_DAM, P_READ_DATA,
    P_WRITE_GAP, P_WRITE_SYNC, P_WRITE_DATA, P_WRITE_CRC, P_READ_ADDRESS,
    P_READ_TRACK_WAIT, P_READ_TRACK, P_WRITE_TRACK_WAIT, P_WRITE_TRACK
};

z80_bit fdif_enabled={0};
z80_bit fdif_active={0};
int fdif_board=FDIF_KDI_A1;
char fdif_rom_file_name[PATH_MAX]="";

static struct s_fdif_drive fdif_drives[FDIF_TOTAL_DRIVES];
static z80_byte fdif_rom[FDIF_ROM_SIZE];
static z80_byte fdif_ram[FDIF_RAM_SIZE];

static int fdif_nested_id_core;
static int fdif_nested_id_poke_byte;
static int fdif_nested_id_poke_byte_no_time;
static int fdif_nested_id_peek_byte;
static int fdif_nested_id_peek_byte_no_time;

//Reloj
static unsigned long long fdif_now=0;
static int fdif_last_t_estados=0;

//Pulsador de la DISCiPLE desde el menu: pendiente, y hasta cuando se mantiene CAPS SHIFT
static int disciple_button=0;
static unsigned long long disciple_caps_until=0;

//Latch
static int fdif_drive=-1;
static int fdif_side=0;
static int fdif_single_density=0;

//DISCiPLE: 1 cuando la RAM esta en 0000 y la ROM en 2000
static int disciple_swap=0;
static unsigned long long disciple_ready=0;

//PIA 6821 de la Opus: registros de salida, direccion y control de los puertos A y B
static z80_byte pia_output[2],pia_direction[2],pia_control[2];

//Registros y estado del FDC
static z80_byte fdc_command,fdc_track,fdc_sector,fdc_data;
static z80_byte fdc_flags;    //CRC, RNF, LOST, DELETED y WP (tipo II/III)
static int fdc_type1=1;
static int fdc_busy,fdc_drq,fdc_motor,fdc_spun_up;
static int fdc_drq_rising;    //para la NMI de la Opus
static enum fdif_phase fdc_phase=P_IDLE;
static enum fdif_phase fdc_after_delay;
static unsigned long long fdc_next;
static unsigned long long fdc_motor_off;
static int fdc_pos;
static int fdc_revs;
static int fdc_count;
static int fdc_direction=1;
static int fdc_steps;
static int fdc_sync;
static int fdc_id_count=-1;
static z80_byte fdc_id[6];
static z80_int fdc_crc;
static z80_byte fdc_shift;
static int fdc_pending_crc;
static int fdc_last_was_mark;

unsigned int fdif_lost_data_counter=0;


static z80_int crc_update(z80_int crc,z80_byte value)
{
    int i;
    crc ^=(z80_int)(value<<8);
    for (i=0;i<8;i++) crc=(crc & 0x8000) ? (z80_int)((crc<<1)^0x1021) : (z80_int)(crc<<1);
    return crc;
}

//CRC despues de las tres marcas A1 y la marca de direccion
static z80_int crc_start(z80_byte address_mark)
{
    return crc_update(0xCDB4,address_mark);
}


//
// Imagenes de disco
//

static void drive_free_tracks(struct s_fdif_drive *d)
{
    int t,s;
    for (t=0;t<FDIF_MAX_TRACKS;t++) {
        for (s=0;s<2;s++) {
            free(d->track[t][s]);
            d->track[t][s]=NULL;
        }
    }
}

static struct s_fdif_track *new_blank_track(void)
{
    struct s_fdif_track *t=calloc(1,sizeof(struct s_fdif_track));
    if (t==NULL) cpu_panic("No enough memory for floppy disk emulation");
    memset(t->data,0x4E,FDIF_TRACK_LEN);
    return t;
}

struct s_raw_writer {
    struct s_fdif_track *t;
    int pos;
};

static void raw_put(struct s_raw_writer *w,z80_byte value,int mark,int times)
{
    while (times-- && w->pos<FDIF_TRACK_LEN) {
        w->t->data[w->pos]=value;
        w->t->mark[w->pos]=mark;
        w->pos++;
    }
}

static void raw_put_crc(struct s_raw_writer *w,z80_int crc,int bad)
{
    if (bad) crc ^=0xFFFF;
    raw_put(w,crc>>8,0,1);
    raw_put(w,crc&255,0,1);
}

//Expande un bloque de pista DSK. Devuelve 0 si ok
static int expand_track(struct s_fdif_track *t,z80_byte *block,int block_len,int extended)
{
    int n=block[0x15];
    int i,j;
    int lengths[FDIF_MAX_SECTORS];
    int fixed=0;
    int offset=0x100;

    if (n>FDIF_MAX_SECTORS) return 1;
    if (n==0) return 0;

    for (i=0;i<n;i++) {
        z80_byte *info=&block[0x18+i*8];
        int length=128<<(info[3]&7);
        int stored=length;
        if (extended) stored=info[6]+256*info[7];
        //Solo una copia de cada sector, con la longitud indicada por su ID
        if (stored<length || offset+stored>block_len) return 1;
        lengths[i]=stored;
        offset +=stored;
        fixed +=12+4+4+2+22+12+4+length+2;
    }

    //Gaps: los estandar si caben, si no, mas cortos
    int preamble=80+12+4+50;
    if (fixed+preamble+n*10>FDIF_TRACK_LEN) preamble=32;
    int gap3=(FDIF_TRACK_LEN-fixed-preamble)/n;
    if (gap3>block[0x16] && block[0x16]>=10) gap3=block[0x16];
    if (gap3>84) gap3=84;
    if (gap3<1) return 1;

    struct s_raw_writer w={t,0};
    if (preamble>32) {
        raw_put(&w,0x4E,0,80);
        raw_put(&w,0,0,12);
        raw_put(&w,0xC2,1,3);
        raw_put(&w,0xFC,0,1);
        raw_put(&w,0x4E,0,50);
    }
    else raw_put(&w,0x4E,0,preamble);

    offset=0x100;
    for (i=0;i<n;i++) {
        z80_byte *info=&block[0x18+i*8];
        int length=128<<(info[3]&7);
        int crc_error=(info[4]|info[5]) & 0x20;
        int data_crc_error=info[5] & 0x20;
        z80_int crc=crc_start(0xFE);

        raw_put(&w,0,0,12);
        raw_put(&w,0xA1,1,3);
        raw_put(&w,0xFE,0,1);
        for (j=0;j<4;j++) {
            raw_put(&w,info[j],0,1);
            crc=crc_update(crc,info[j]);
        }
        raw_put_crc(&w,crc,crc_error && !data_crc_error);
        raw_put(&w,0x4E,0,22);

        z80_byte dam=(info[5] & 0x40) ? 0xF8 : 0xFB;
        raw_put(&w,0,0,12);
        raw_put(&w,0xA1,1,3);
        raw_put(&w,dam,0,1);
        crc=crc_start(dam);
        for (j=0;j<length;j++) {
            raw_put(&w,block[offset+j],0,1);
            crc=crc_update(crc,block[offset+j]);
        }
        raw_put_crc(&w,crc,data_crc_error);
        raw_put(&w,0x4E,0,gap3);
        offset +=lengths[i];
    }
    return 0;
}

struct s_found_sector {
    z80_byte id[4];
    int id_ok;
    int has_data;
    int data_pos;    //primer byte de datos
    int length;
    int data_ok;
    z80_byte dam;
};

static z80_byte raw_at(struct s_fdif_track *t,int pos)
{
    return t->data[pos%FDIF_TRACK_LEN];
}

static int raw_is_address_mark(struct s_fdif_track *t,int pos)
{
    int i;
    for (i=0;i<3;i++) {
        int p=(pos+i)%FDIF_TRACK_LEN;
        if (!t->mark[p] || t->data[p]!=0xA1) return 0;
    }
    return !t->mark[(pos+3)%FDIF_TRACK_LEN];
}

//Decodifica los sectores de una pista en bruto, tal como los encontraria el FDC
static int scan_track(struct s_fdif_track *t,struct s_found_sector *found)
{
    int n=0;
    int pos,i;

    for (pos=0;pos<FDIF_TRACK_LEN && n<FDIF_MAX_SECTORS;pos++) {
        if (!raw_is_address_mark(t,pos) || raw_at(t,pos+3)!=0xFE) continue;

        struct s_found_sector *f=&found[n++];
        memset(f,0,sizeof(*f));
        z80_int crc=crc_start(0xFE);
        for (i=0;i<6;i++) {
            z80_byte b=raw_at(t,pos+4+i);
            crc=crc_update(crc,b);
            if (i<4) f->id[i]=b;
        }
        f->id_ok=(crc==0);
        f->length=128<<(f->id[3]&3);

        int start=pos+10;
        for (i=0;i<=FDIF_DAM_WINDOW;i++) {
            if (!raw_is_address_mark(t,start+i)) continue;
            f->dam=raw_at(t,start+i+3);
            if (f->dam<0xF8 || f->dam>0xFB) break;
            f->has_data=1;
            f->data_pos=start+i+4;
            crc=crc_start(f->dam);
            int j;
            for (j=0;j<f->length+2;j++) crc=crc_update(crc,raw_at(t,f->data_pos+j));
            f->data_ok=(crc==0);
            break;
        }
    }
    return n;
}

static int raw_track_offset(struct s_fdif_drive *d,int t,int s)
{
    int n=(d->format==IMG_SIDES_ALTERNATE) ? t*d->raw_sides+s : s*d->raw_tracks+t;
    return n*d->raw_sectors*(128<<d->raw_size_code);
}

//Obtiene la geometria de una imagen en bruto por su longitud y, para la Opus, por su sector de arranque. Devuelve 0 si ok
static int raw_geometry(struct s_fdif_drive *d,char *name,z80_byte *image,long size)
{
    int opus=!util_compare_file_extension(name,"opd") || !util_compare_file_extension(name,"opu");
    int mgt=!util_compare_file_extension(name,"mgt") || !util_compare_file_extension(name,"img");

    if (!opus && !mgt) opus=(fdif_board==FDIF_OPUS);

    if (opus) {
        d->format=IMG_SIDE_AFTER_SIDE;
        d->raw_first_sector=0;
        d->raw_tracks=image[2];
        d->raw_sectors=image[3];
        d->raw_sides=(image[4] & 0x10) ? 2 : 1;
        d->raw_size_code=image[4]>>6;
        if (d->raw_tracks>=35 && d->raw_tracks<=FDIF_MAX_TRACKS && d->raw_sectors>=1 && d->raw_sectors<=FDIF_MAX_SECTORS
            && raw_track_offset(d,d->raw_tracks-1,d->raw_sides-1)+d->raw_sectors*(128<<d->raw_size_code)==size) return 0;
        d->raw_sectors=18;
        d->raw_size_code=1;
    }
    else {
        d->format=util_compare_file_extension(name,"img") ? IMG_SIDES_ALTERNATE : IMG_SIDE_AFTER_SIDE;
        d->raw_first_sector=1;
        d->raw_sectors=10;
        d->raw_size_code=2;
    }

    long side=40L*d->raw_sectors*(128<<d->raw_size_code);
    if (size!=side && size!=side*2 && size!=side*4) return 1;
    d->raw_tracks=(size==side) ? 40 : 80;
    d->raw_sides=(size==side*4) ? 2 : 1;
    return 0;
}

//Sector, contado desde 0, que una imagen en bruto tiene en una posicion de una pista. La imagen no indica el orden en
//que se escribieron los sectores, asi que reciben el orden del comando FORMAT de la interfaz: con otro, el disco
//emulado seria mucho mas lento o mas rapido que uno real.
//Opus, 18 sectores: 7 14 3 10..., uno menos en cada pista. +D y DISCiPLE: 1 a 10, dos menos en cada pista
static int raw_sector_at(struct s_fdif_drive *d,int track,int position)
{
    int n=d->raw_sectors;
    if (d->raw_first_sector==0) return (n==18) ? (7*position+7+17*track)%18 : position;
    return (position+(n-2)*track)%n;
}

static int raw_load(struct s_fdif_drive *d,z80_byte *image)
{
    int length=128<<d->raw_size_code;
    int track_length=d->raw_sectors*length;
    int t,s,i;
    int error=0;
    z80_byte *block=malloc(0x100+track_length);
    if (block==NULL) return 1;

    d->tracks=d->raw_tracks;
    d->sides=d->raw_sides;
    for (t=0;t<d->tracks;t++) {
        for (s=0;s<d->sides;s++) {
            //Como una pista de un archivo DSK
            memset(block,0,0x100);
            block[0x15]=d->raw_sectors;
            block[0x16]=24;    //gap 3
            for (i=0;i<d->raw_sectors;i++) {
                z80_byte *info=&block[0x18+i*8];
                info[0]=t;
                info[1]=s;
                info[2]=d->raw_first_sector+raw_sector_at(d,t,i);
                info[3]=d->raw_size_code;
            }
            for (i=0;i<d->raw_sectors;i++)
                memcpy(&block[0x100+i*length],&image[raw_track_offset(d,t,s)+raw_sector_at(d,t,i)*length],length);
            d->track[t][s]=new_blank_track();
            if (expand_track(d->track[t][s],block,0x100+track_length,0)) error=1;
        }
    }
    free(block);
    return error;
}

//Devuelve 0 si se ha escrito, 1 si el disco ya no cabe en el formato del archivo, 2 si hay error de escritura
static int raw_save(struct s_fdif_drive *d)
{
    int length=128<<d->raw_size_code;
    long size=(long)d->raw_tracks*d->raw_sides*d->raw_sectors*length;
    int t,s,i,j;

    if (d->tracks!=d->raw_tracks || d->sides!=d->raw_sides) return 1;

    z80_byte *image=malloc(size);
    if (image==NULL) return 2;

    for (t=0;t<d->tracks;t++) {
        for (s=0;s<d->sides;s++) {
            struct s_found_sector found[FDIF_MAX_SECTORS];
            struct s_fdif_track *track=d->track[t][s];
            z80_byte seen[FDIF_MAX_SECTORS];
            int n=scan_track(track,found);
            int wrong=(n!=d->raw_sectors);

            memset(seen,0,sizeof(seen));
            for (i=0;i<n && !wrong;i++) {
                int sector=found[i].id[2]-d->raw_first_sector;
                if (found[i].id[0]!=t || sector<0 || sector>=n || seen[sector] || found[i].id[3]!=d->raw_size_code
                    || !found[i].id_ok || !found[i].has_data || !found[i].data_ok || found[i].dam==0xF8) wrong=1;
                else {
                    z80_byte *to=&image[raw_track_offset(d,t,s)+sector*length];
                    seen[sector]=1;
                    for (j=0;j<length;j++) to[j]=raw_at(track,found[i].data_pos+j);
                }
            }
            if (wrong) {
                free(image);
                return 1;
            }
        }
    }

    int error=2;
    FILE *f=fopen(d->file_name,"wb");
    if (f!=NULL) {
        if ((long)fwrite(image,1,size,f)==size) error=0;
        if (fclose(f)) error=2;
    }
    free(image);
    return error;
}

static void dsk_save(struct s_fdif_drive *d);

static void drive_flush(struct s_fdif_drive *d)
{
    if (!d->inserted || !d->dirty) return;
    d->dirty=0;

    if (d->format!=IMG_DSK) {
        int result=raw_save(d);
        if (result==0) debug_printf(VERBOSE_INFO,"Floppy interface: disk written to %s",d->file_name);
        if (result==2) debug_printf(VERBOSE_ERR,"Floppy interface: can not write disk file %s",d->file_name);
        if (result!=1) return;
        if (strlen(d->file_name)+5>PATH_MAX) return;
        strcat(d->file_name,".dsk");
        d->format=IMG_DSK;
        debug_printf(VERBOSE_ERR,"Floppy interface: the disk does not fit its image format any more, saved as %s",d->file_name);
    }
    dsk_save(d);
}

static void dsk_save(struct s_fdif_drive *d)
{
    z80_byte header[256];
    int t,s,i,j;
    int error=0;

    memset(header,0,sizeof(header));
    memcpy(header,"EXTENDED CPC DSK File\r\nDisk-Info\r\n",34);
    memcpy(&header[0x22],"ZEsarUX fdif  ",14);
    header[0x30]=d->tracks;
    header[0x31]=d->sides;

    FILE *f=fopen(d->file_name,"wb");
    if (f==NULL) {
        debug_printf(VERBOSE_ERR,"Floppy interface: can not write disk file %s",d->file_name);
        return;
    }
    if (fwrite(header,1,256,f)!=256) error=1;

    for (t=0;t<d->tracks;t++) {
        for (s=0;s<d->sides;s++) {
            struct s_found_sector found[FDIF_MAX_SECTORS];
            z80_byte info[256];
            struct s_fdif_track *track=d->track[t][s];
            int n=scan_track(track,found);
            if (n==0) continue;    //sin formatear: longitud 0 en la tabla

            memset(info,0,sizeof(info));
            memcpy(info,"Track-Info\r\n",12);
            info[0x10]=t;
            info[0x11]=s;
            info[0x14]=found[0].id[3];
            info[0x15]=n;
            info[0x16]=0x4E;
            info[0x17]=0xE5;
            int size=0;
            for (i=0;i<n;i++) {
                z80_byte *p=&info[0x18+i*8];
                int length=128<<(found[i].id[3]&7);
                memcpy(p,found[i].id,4);
                if (!found[i].id_ok) p[4]|=0x20;
                if (!found[i].has_data) p[5]|=0x01;
                else if (!found[i].data_ok) {
                    p[4]|=0x20;
                    p[5]|=0x20;
                }
                if (found[i].dam==0xF8) p[5]|=0x40;
                p[6]=length&255;
                p[7]=length>>8;
                size +=length;
            }
            int padded=(size+255)&~255;
            header[0x34+t*d->sides+s]=(padded+256)>>8;
            if (fwrite(info,1,256,f)!=256) error=1;
            for (i=0;i<n;i++) {
                int length=128<<(found[i].id[3]&7);
                for (j=0;j<length;j++) {
                    z80_byte b=found[i].has_data ? raw_at(track,found[i].data_pos+j) : 0;
                    if (fputc(b,f)==EOF) error=1;
                }
            }
            for (i=size;i<padded;i++) fputc(0,f);
        }
    }

    //Otra vez, ahora con la tabla de longitudes de pista
    fseek(f,0,SEEK_SET);
    if (fwrite(header,1,256,f)!=256) error=1;
    if (fclose(f)) error=1;
    if (error) debug_printf(VERBOSE_ERR,"Floppy interface: error writing disk file %s",d->file_name);
    else debug_printf(VERBOSE_INFO,"Floppy interface: disk written to %s",d->file_name);
}

static void flush_all(void)
{
    int i;
    for (i=0;i<FDIF_TOTAL_DRIVES;i++) drive_flush(&fdif_drives[i]);
}

void fdif_flush_contents_to_disk(void)
{
    FDIF_LOCK();
    flush_all();
    FDIF_UNLOCK();
}

static void drive_eject(struct s_fdif_drive *d)
{
    drive_flush(d);
    drive_free_tracks(d);
    d->inserted=0;
    d->file_name[0]=0;
}

void fdif_eject(int drive)
{
    FDIF_LOCK();
    drive_eject(&fdif_drives[drive]);
    FDIF_UNLOCK();
}

static int drive_insert(struct s_fdif_drive *d,char *file_name)
{

    //file_name puede ser el propio buffer de la unidad
    char name[PATH_MAX];
    strncpy(name,file_name,PATH_MAX-1);
    name[PATH_MAX-1]=0;
    drive_eject(d);

    FILE *f=fopen(name,"rb");
    if (f==NULL) {
        debug_printf(VERBOSE_ERR,"Floppy interface: can not open disk file %s",name);
        return 1;
    }
    fseek(f,0,SEEK_END);
    long size=ftell(f);
    fseek(f,0,SEEK_SET);

    z80_byte *image=NULL;
    if (size>=256 && size<4*1024*1024) image=malloc(size);
    if (image==NULL || (long)fread(image,1,size,f)!=size) {
        fclose(f);
        free(image);
        debug_printf(VERBOSE_ERR,"Floppy interface: %s is not a disk image",name);
        return 1;
    }
    fclose(f);

    int extended=!memcmp(image,"EXTENDED",8);
    int is_dsk=extended || !memcmp(image,"MV - CPC",8);
    int error=0;
    d->format=IMG_DSK;
    d->tracks=image[0x30];
    d->sides=image[0x31];
    if (!is_dsk) {
        error=raw_geometry(d,name,image,size);
        if (!error) error=raw_load(d,image);
    }
    if (d->tracks<1 || d->tracks>FDIF_MAX_TRACKS || d->sides<1 || d->sides>2) error=1;

    long offset=256;
    int t,s;
    for (t=0;t<d->tracks && is_dsk && !error;t++) {
        for (s=0;s<d->sides && !error;s++) {
            int block_len=image[0x32]+256*image[0x33];
            if (extended) block_len=image[0x34+t*d->sides+s]*256;
            d->track[t][s]=new_blank_track();
            if (block_len==0) continue;
            if (block_len<256 || offset+256>size) {
                error=1;
                break;
            }
            //Algunas herramientas recortan el relleno de la ultima pista
            if (offset+block_len>size) block_len=size-offset;
            if (expand_track(d->track[t][s],&image[offset],block_len,extended)) error=1;
            offset +=block_len;
        }
    }
    free(image);

    if (error) {
        drive_free_tracks(d);
        debug_printf(VERBOSE_ERR,"Floppy interface: %s: not a DSK, MGT, IMG or OPD file, or its track layout is not supported",name);
        return 1;
    }

    //Siempre dos caras y todas las pistas que alcanza la cabeza: FORMAT puede usarlas
    for (t=0;t<FDIF_MAX_TRACKS;t++) {
        for (s=0;s<2;s++) if (d->track[t][s]==NULL) d->track[t][s]=new_blank_track();
    }

    strcpy(d->file_name,name);
    d->inserted=1;
    d->dirty=0;
    return 0;
}

//Devuelve 0 si ok
int fdif_insert(int drive,char *file_name)
{
    if (drive<0 || drive>=FDIF_TOTAL_DRIVES) return 1;
    FDIF_LOCK();
    int error=drive_insert(&fdif_drives[drive],file_name);
    FDIF_UNLOCK();
    return error;
}

char *fdif_get_file_name(int drive)
{
    return fdif_drives[drive].file_name;
}

int fdif_get_write_protect(int drive)
{
    return fdif_drives[drive].write_protect;
}

void fdif_set_write_protect(int drive,int value)
{
    fdif_drives[drive].write_protect=value;
}


//
// WD1770
//

static int board_is_kdi(void)
{
    return fdif_board==FDIF_KDI_A1 || fdif_board==FDIF_KDI_A6;
}

static struct s_fdif_drive *selected_drive(void)
{
    if (fdif_drive<0) return NULL;
    return &fdif_drives[fdif_drive];
}

static struct s_fdif_track *selected_track(void)
{
    struct s_fdif_drive *d=selected_drive();
    if (d==NULL || !d->inserted) return NULL;
    return d->track[d->head][fdif_side];
}

static int track_zero(void)
{
    struct s_fdif_drive *d=selected_drive();
    return d!=NULL && d->head==0;
}

static void fdc_end(void)
{
    fdc_phase=P_IDLE;
    fdc_busy=0;
    fdc_motor_off=fdc_next+FDIF_MOTOR_OFF_REVS*FDIF_PS_REV;
}

//Fases del byte: situa la cabeza en la celda de byte que tiene debajo en el momento fdc_next
static void start_byte_phase(enum fdif_phase phase)
{
    unsigned long long cell=fdc_next/FDIF_PS_BYTE+1;
    fdc_pos=cell%FDIF_TRACK_LEN;
    fdc_next=(cell+1)*FDIF_PS_BYTE;
    fdc_revs=0;
    fdc_count=0;
    fdc_sync=0;
    fdc_id_count=-1;
    fdc_phase=phase;
}

static void set_drq(int value)
{
    if (value && !fdc_drq) fdc_drq_rising=1;
    fdc_drq=value;
}

static void set_drq_with_byte(z80_byte value)
{
    if (fdc_drq) {
        fdc_flags |=ST_LOST;
        fdif_lost_data_counter++;
    }
    fdc_data=value;
    set_drq(1);
}

//Toma del registro de datos el siguiente byte a escribir
static void load_shift(int ask_another)
{
    if (fdc_drq) {
        fdc_flags |=ST_LOST;
        fdif_lost_data_counter++;
        fdc_shift=0;
    }
    else fdc_shift=fdc_data;
    set_drq(ask_another);
}

static void put_cell(z80_byte value,int mark)
{
    struct s_fdif_drive *d=selected_drive();
    struct s_fdif_track *t=selected_track();
    if (t==NULL) return;
    t->data[fdc_pos]=value;
    t->mark[fdc_pos]=mark && !fdif_single_density;
    d->dirty=1;
    if (d->head>=d->tracks) d->tracks=d->head+1;
    if (fdif_side>=d->sides) d->sides=fdif_side+1;
}

//Devuelve 1 cuando ha pasado un campo ID completo con CRC correcto, -1 con CRC erroneo
static int feed_id(z80_byte b,int mark)
{
    if (fdif_single_density) return 0;
    if (mark) {
        fdc_id_count=-1;
        if (b==0xA1) fdc_sync++;
        else fdc_sync=0;
        return 0;
    }
    if (fdc_id_count>=0) {
        fdc_crc=crc_update(fdc_crc,b);
        fdc_id[fdc_id_count++]=b;
        if (fdc_id_count<6) return 0;
        fdc_id_count=-1;
        return fdc_crc==0 ? 1 : -1;
    }
    if (fdc_sync>=3 && b==0xFE) {
        fdc_id_count=0;
        fdc_crc=crc_start(0xFE);
    }
    fdc_sync=0;
    return 0;
}

static void begin_command_body(void)
{
    int group=fdc_command>>4;
    struct s_fdif_drive *d=selected_drive();

    if (group<8) {
        fdc_steps=0;
        fdc_phase=P_STEP;
        return;
    }
    if (group==0xA || group==0xB || group==0xF) {
        if (d!=NULL && d->inserted && d->write_protect) {
            fdc_flags |=ST_WP;
            fdc_end();
            return;
        }
    }
    switch (group) {
        case 0xC:
            start_byte_phase(P_READ_ADDRESS);
        break;
        case 0xE:
            start_byte_phase(P_READ_TRACK_WAIT);
        break;
        case 0xF:
            start_byte_phase(P_WRITE_TRACK_WAIT);
            set_drq(1);
        break;
        default:
            start_byte_phase(P_ID);
        break;
    }
}

static void head_step(void)
{
    struct s_fdif_drive *d=selected_drive();
    if (d==NULL) return;
    d->head +=fdc_direction;
    if (d->head<0) d->head=0;
    if (d->head>=FDIF_MAX_TRACKS) d->head=FDIF_MAX_TRACKS-1;
}

static void type1_done(void)
{
    if (fdc_command & 0x04) {
        fdc_next +=fdif_boards[fdif_board].settle_ms*FDIF_PS_MS;
        fdc_after_delay=P_ID;
        fdc_phase=P_SETTLE;
    }
    else fdc_end();
}

static void do_step_phase(void)
{
    int group=fdc_command>>4;

    if (group<2) {    //Restore, Seek
        if (group==0) {
            if (track_zero()) {
                fdc_track=0;
                type1_done();
                return;
            }
            if (fdc_steps==255) {
                fdc_flags |=ST_RNF;
                fdc_end();
                return;
            }
            fdc_direction=-1;
        }
        else {
            if (fdc_track==fdc_data) {
                type1_done();
                return;
            }
            fdc_direction=(fdc_data>fdc_track) ? 1 : -1;
            fdc_track +=fdc_direction;
        }
    }
    else {            //Step, Step in, Step out
        if (fdc_steps==1) {
            type1_done();
            return;
        }
        if (group>=6) fdc_direction=-1;
        else if (group>=4) fdc_direction=1;
        if (group & 1) fdc_track +=fdc_direction;
    }

    if (fdc_direction==-1 && track_zero()) {
        if (group==1 || (group & 1)) {
            fdc_track=0;
            type1_done();
            return;
        }
    }
    else head_step();
    fdc_steps++;
    fdc_next +=fdif_boards[fdif_board].step_ms[fdc_command & 3]*FDIF_PS_MS;
}

//Procesa la celda de byte que acaba de pasar bajo la cabeza
static void do_byte(struct s_fdif_track *t)
{
    z80_byte b=t->data[fdc_pos];
    int mark=t->mark[fdc_pos];
    int last_cell=(fdc_pos==FDIF_TRACK_LEN-1);
    int size=128<<(fdc_id[3]&3);
    int r;

    switch (fdc_phase) {

        case P_SPINUP:
            if (last_cell && fdc_revs+1>=FDIF_SPINUP_REVS) {
                fdc_spun_up=1;
                if (!fdc_type1 && (fdc_command & 0x04)) {
                    fdc_next +=fdif_boards[fdif_board].settle_ms*FDIF_PS_MS;
                    fdc_after_delay=P_IDLE;
                    fdc_phase=P_SETTLE;
                }
                else begin_command_body();
                return;
            }
        break;

        case P_ID:
            r=feed_id(b,mark);
            if (r==-1) fdc_flags |=ST_CRC;
            if (r==1 && fdc_id[0]==fdc_track && (fdc_type1 || fdc_id[2]==fdc_sector)) {
                fdc_flags &=~ST_CRC;
                if (fdc_type1) {
                    fdc_end();
                    return;
                }
                fdc_count=0;
                fdc_sync=0;
                fdc_phase=(fdc_command & 0x20) ? P_WRITE_GAP : P_DAM;
            }
            else if (last_cell && fdc_revs+1>=FDIF_RNF_REVS) {
                fdc_flags |=ST_RNF;
                fdc_end();
                return;
            }
        break;

        case P_DAM:
            fdc_count++;
            if (mark && b==0xA1) fdc_sync++;
            else {
                if (fdc_sync>=3 && !mark && b>=0xF8 && b<=0xFB) {
                    fdc_flags &=~ST_DELETED;
                    if (b<0xFA) fdc_flags |=ST_DELETED;
                    fdc_crc=crc_start(b);
                    fdc_count=0;
                    fdc_phase=P_READ_DATA;
                    break;
                }
                fdc_sync=0;
                if (fdc_count>FDIF_DAM_WINDOW) {
                    fdc_id_count=-1;
                    fdc_phase=P_ID;
                }
            }
        break;

        case P_READ_DATA:
            fdc_crc=crc_update(fdc_crc,b);
            if (fdc_count<size) set_drq_with_byte(b);
            fdc_count++;
            if (fdc_count==size+2) {
                if (fdc_crc!=0) fdc_flags |=ST_CRC;
                if (fdc_crc!=0 || !(fdc_command & 0x10)) {
                    fdc_end();
                    return;
                }
                fdc_sector++;
                start_byte_phase(P_ID);
                return;
            }
        break;

        case P_WRITE_GAP:
            fdc_count++;
            if (fdc_count==2) set_drq(1);
            if (fdc_count==FDIF_WRITE_GAP) {
                if (fdc_drq) {
                    fdc_flags |=ST_LOST;
                    fdif_lost_data_counter++;
                    fdc_drq=0;
                    fdc_end();
                    return;
                }
                fdc_count=0;
                fdc_phase=P_WRITE_SYNC;
            }
        break;

        case P_WRITE_SYNC:
            if (fdc_count<12) put_cell(0,0);
            else if (fdc_count<15) put_cell(0xA1,1);
            else {
                z80_byte dam=(fdc_command & 1) ? 0xF8 : 0xFB;
                put_cell(dam,0);
                fdc_crc=crc_start(dam);
                load_shift(1);
                fdc_count=-1;
                fdc_phase=P_WRITE_DATA;
            }
            fdc_count++;
        break;

        case P_WRITE_DATA:
            put_cell(fdc_shift,0);
            fdc_crc=crc_update(fdc_crc,fdc_shift);
            fdc_count++;
            if (fdc_count<size) load_shift(fdc_count<size-1);
            else {
                fdc_count=0;
                fdc_phase=P_WRITE_CRC;
            }
        break;

        case P_WRITE_CRC:
            if (fdc_count==0) put_cell(fdc_crc>>8,0);
            else if (fdc_count==1) put_cell(fdc_crc&255,0);
            else {
                put_cell(0xFF,0);
                if (!(fdc_command & 0x10)) {
                    fdc_end();
                    return;
                }
                fdc_sector++;
                start_byte_phase(P_ID);
                return;
            }
            fdc_count++;
        break;

        case P_READ_ADDRESS:
            if (fdc_id_count>=0 && !mark) set_drq_with_byte(b);
            r=feed_id(b,mark);
            if (r!=0) {
                if (r==-1) fdc_flags |=ST_CRC;
                fdc_sector=fdc_id[0];
                fdc_end();
                return;
            }
            if (last_cell && fdc_revs+1>=FDIF_RNF_REVS) {
                fdc_flags |=ST_RNF;
                fdc_end();
                return;
            }
        break;

        case P_READ_TRACK_WAIT:
            if (last_cell) fdc_phase=P_READ_TRACK;
        break;

        case P_READ_TRACK:
            set_drq_with_byte(b);
            if (last_cell) {
                fdc_end();
                return;
            }
        break;

        case P_WRITE_TRACK_WAIT:
            if (last_cell) {
                if (fdc_drq) {
                    fdc_flags |=ST_LOST;
                    fdif_lost_data_counter++;
                    fdc_drq=0;
                    fdc_end();
                    return;
                }
                load_shift(1);
                fdc_pending_crc=0;
                fdc_last_was_mark=0;
                fdc_phase=P_WRITE_TRACK;
            }
        break;

        case P_WRITE_TRACK:
            if (fdc_pending_crc) {
                put_cell(fdc_crc&255,0);
                fdc_pending_crc=0;
                fdc_last_was_mark=0;
            }
            else if (fdc_shift==0xF5) {
                if (!fdc_last_was_mark) fdc_crc=0xFFFF;
                put_cell(0xA1,1);
                fdc_crc=crc_update(fdc_crc,0xA1);
                fdc_last_was_mark=1;
            }
            else if (fdc_shift==0xF6) {
                put_cell(0xC2,1);
                fdc_last_was_mark=0;
            }
            else if (fdc_shift==0xF7) {
                put_cell(fdc_crc>>8,0);
                fdc_pending_crc=1;
            }
            else {
                put_cell(fdc_shift,0);
                fdc_crc=crc_update(fdc_crc,fdc_shift);
                fdc_last_was_mark=0;
            }
            if (last_cell) {
                fdc_drq=0;
                fdc_end();
                return;
            }
            //F7 ocupa dos celdas: el siguiente byte se toma despues de la segunda
            if (!fdc_pending_crc) load_shift(1);
        break;

        default:
        break;
    }

    fdc_next +=FDIF_PS_BYTE;
    if (last_cell) {
        fdc_pos=0;
        fdc_revs++;
    }
    else fdc_pos++;
}

//El disco gira al paso de la CPU: las ROM miden los tiempos contando instrucciones, y con un turbo de 4X
//o mas la de la KDI daba "Drive inoperable" con un disco que girase siempre a 300 rpm reales
static void fdif_update_clock(void)
{
    int delta=t_estados-fdif_last_t_estados;
    //Fin de frame: el emulador resta un frame completo a t_estados
    if (delta< -(screen_testados_total/2)) delta +=screen_testados_total;
    fdif_last_t_estados=t_estados;
    if (delta<=0) return;
    unsigned long long ps=MACHINE_IS_SPECTRUM_16_48 ? FDIF_PS_T_48K : FDIF_PS_T_128K;
    fdif_now +=(unsigned long long)delta*ps;
}

static void fdc_run(void)
{
    fdif_update_clock();

    while (fdc_phase!=P_IDLE && fdc_next<=fdif_now) {
        if (fdc_phase==P_STEP) do_step_phase();
        else if (fdc_phase==P_SETTLE) {
            if (fdc_after_delay==P_ID) start_byte_phase(P_ID);
            else begin_command_body();
        }
        else {
            struct s_fdif_track *t=selected_track();
            if (t==NULL) {
                //Sin pulsos de indice: el chip espera para siempre, como el real
                unsigned long long cell=fdif_now/FDIF_PS_BYTE+1;
                fdc_pos=cell%FDIF_TRACK_LEN;
                fdc_next=(cell+1)*FDIF_PS_BYTE;
                fdc_revs=0;
                break;
            }
            do_byte(t);
        }
    }

    if (fdc_phase==P_IDLE && fdc_motor && fdif_now>=fdc_motor_off) {
        fdc_motor=0;
        fdc_spun_up=0;
        flush_all();
    }
}

static void fdc_write_command(z80_byte value)
{
    int group=value>>4;

    if (group==0xD) {    //Force interrupt
        if (fdc_busy) {
            fdc_next=fdif_now;
            fdc_end();
            fdc_drq=0;
        }
        else if ((fdc_command>>4)!=0xF || !board_is_kdi()) {
            fdc_type1=1;
            fdc_flags=0;
        }
        if (fdif_boards[fdif_board].interrupt_starts_motor) {
            fdc_motor=1;
            fdc_spun_up=1;
            fdc_motor_off=fdif_now+FDIF_MOTOR_OFF_REVS*FDIF_PS_REV;
        }
        //KDI: despues de un Write Track se mantiene el estado de ese comando. Esto se deduce de la ROM K-DOS, no esta
        //medido en un chip real: su FORMAT (0C1A-0C27) envia D8 y D0 justo despues del final de la pista, en el
        //pulso de indice, y toma los bits 1 y 2 como errores: con el estado de tipo I son INDEX y TR00, y
        //FORMAT nunca podria funcionar. La hoja de datos pide el estado de tipo I para todos los comandos.
        return;
    }
    if (fdc_busy) return;

    fdc_command=value;
    fdc_type1=(group<8);
    fdc_flags=0;
    fdc_drq=0;
    fdc_busy=1;
    fdc_next=fdif_now;
    generic_footertext_print_operating("DISK");

    if (group==0) {
        fdc_track=0xFF;
        fdc_data=0;
    }

    int was_running=fdc_motor;
    fdc_motor=1;
    if (!was_running && !(value & 0x08)) {
        start_byte_phase(P_SPINUP);
        return;
    }
    fdc_spun_up=1;
    if (!fdc_type1 && (value & 0x04)) {
        fdc_next +=fdif_boards[fdif_board].settle_ms*FDIF_PS_MS;
        fdc_after_delay=P_IDLE;
        fdc_phase=P_SETTLE;
        return;
    }
    begin_command_body();
}

static z80_byte fdc_read_status(void)
{
    z80_byte status=fdc_flags & (ST_CRC|ST_RNF);
    if (fdc_busy) status |=ST_BUSY;
    if (fdc_motor) status |=ST_MOTOR;

    if (fdc_type1) {
        struct s_fdif_drive *d=selected_drive();
        if (fdc_spun_up) status |=ST_SPINUP;
        if (track_zero()) status |=ST_TR00;
        if (d!=NULL && d->inserted) {
            if (d->write_protect) status |=ST_WP;
            if (fdc_motor && (fdif_now/FDIF_PS_BYTE)%FDIF_TRACK_LEN<FDIF_INDEX_BYTES) status |=ST_INDEX;
        }
    }
    else {
        status |=fdc_flags & (ST_LOST|ST_DELETED|ST_WP);
        if (fdc_drq) status |=ST_DRQ;
    }
    return status;
}


//
// Interfaz
//

//KDI: direccion de E/S tal como la ve el decodificador de la placa A1
static z80_byte kdi_decode_port(z80_byte port)
{
    if (fdif_board!=FDIF_KDI_A6) return port;
    return (port & 0xBD) | ((port & 0x02)<<5) | ((port & 0x40)>>5);
}

static void select_drive(int drive,int side)
{
    fdif_drive=drive;
    fdif_side=side;
}

//Registros del FDC: 0 comando/estado, 1 pista, 2 sector, 3 datos
static z80_byte fdc_read_register(int reg)
{
    fdc_run();
    switch (reg) {
        case 0:
            return fdc_read_status();
        case 1:
            return fdc_track;
        case 2:
            return fdc_sector;
        default:
            fdc_drq=0;
            return fdc_data;
    }
}

static void fdc_write_register(int reg,z80_byte value)
{
    fdc_run();
    switch (reg) {
        case 0:
            fdc_write_command(value);
        break;
        case 1:
            fdc_track=value;
        break;
        case 2:
            fdc_sector=value;
        break;
        default:
            fdc_data=value;
            fdc_drq=0;
        break;
    }
}

//Registro del FDC en un puerto de E/S, o -1
static int fdc_register_of_port(z80_byte port)
{
    switch (fdif_board) {
        case FDIF_PLUSD:
            return (port & 0x66)==0x62 ? (port>>3) & 3 : -1;
        case FDIF_DISCIPLE:
            return (port & 0x3F)==0x1B ? port>>6 : -1;
        case FDIF_OPUS:
            return -1;
        default:
            port=kdi_decode_port(port);
            if ((port & 0xF5)!=0xE5) return -1;
            return ((port>>1) & 1) | ((port>>2) & 2);
    }
}

static int disciple_awake(void)
{
    fdif_update_clock();
    return fdif_now>=disciple_ready;
}

//Devuelve 1 si el puerto pertenece a la interfaz
int fdif_in_port(z80_byte puerto_l,z80_byte *value)
{
    int found=1;
    int reg=fdc_register_of_port(puerto_l);

    FDIF_LOCK();
    if (reg>=0) *value=fdc_read_register(reg);
    else if (fdif_board==FDIF_PLUSD && (puerto_l & 0x7E)==0x66) {
        fdif_active.v=1;
        *value=0xFF;
    }
    //Bit 7: impresora ocupada
    else if (fdif_board==FDIF_PLUSD && (puerto_l & 0x7E)==0x76) *value=0;
    //Joystick Kempston, bit 6: impresora lista. Bit 7: linea de red, 1 = en reposo. Con 0, un DOS con numero de estacion
    //(NSTAT) cree que otro Spectrum esta enviando y lo espera en cada interrupcion
    else if (fdif_board==FDIF_DISCIPLE && puerto_l==0x1F) *value=(get_kempston_value() & 0x1F) | 0xC0;
    else if (fdif_board==FDIF_DISCIPLE && puerto_l==0x7B) {
        if (disciple_awake()) disciple_swap=0;
        *value=0xFF;
    }
    else if (fdif_board==FDIF_DISCIPLE && puerto_l==0xBB) {
        if (disciple_awake()) fdif_active.v=1;
        *value=0xFF;
    }
    else found=0;
    FDIF_UNLOCK();
    return found;
}

static void kdi_out_port(z80_byte port,z80_byte value)
{
    int i;
    int drive=-1;

    switch (kdi_decode_port(port)) {
        case 0xDF:
            fdc_run();
            for (i=3;i>=0;i--) if (value & (2<<i)) drive=i;
            select_drive(drive,value & 1);
        break;
        case 0xFD:
            fdif_active.v=1;
        break;
        case 0xD7:
            fdif_active.v=0;
        break;
    }
}

static void plusd_out_port(z80_byte port,z80_byte value)
{
    switch (port & 0x7E) {
        case 0x6E:
            fdc_run();
            select_drive((value & 1) ? 0 : (value & 2) ? 1 : -1,value>>7);
        break;
        case 0x66:
            fdif_active.v=0;
        break;
    }
}

static void disciple_out_port(z80_byte port,z80_byte value)
{
    switch (port) {
        case 0x1F:
            fdc_run();
            select_drive((value & 1) ? 0 : 1,(value>>1) & 1);
            fdif_single_density=(value>>2) & 1;
        break;
        case 0x7B:
            if (disciple_awake()) disciple_swap=1;
        break;
        case 0xBB:
            if (disciple_awake()) fdif_active.v=0;
        break;
    }
}

void fdif_out_port(z80_byte puerto_l,z80_byte value)
{
    int reg=fdc_register_of_port(puerto_l);

    FDIF_LOCK();
    if (reg>=0) fdc_write_register(reg,value);
    else if (fdif_board==FDIF_PLUSD) plusd_out_port(puerto_l,value);
    else if (fdif_board==FDIF_DISCIPLE) disciple_out_port(puerto_l,value);
    else if (board_is_kdi()) kdi_out_port(puerto_l,value);
    FDIF_UNLOCK();
}


//
// PIA 6821 de la Opus. El puerto A tiene pull-up; su bit 6 es la linea de impresora ocupada (nunca ocupada)
//

static z80_byte pia_read(int reg)
{
    int port=reg>>1;
    //Bit 6 del puerto A: ha llegado el acuse de recibo de la impresora
    if (reg & 1) return (pia_control[port] & 0x3F) | (port==0 ? 0x40 : 0);
    if (!(pia_control[port] & 4)) return pia_direction[port];
    z80_byte in=(port==0) ? 0xBF : 0xFF;
    return (pia_output[port] & pia_direction[port]) | (in & ~pia_direction[port]);
}

static void pia_write(int reg,z80_byte value)
{
    int port=reg>>1;
    if (reg & 1) pia_control[port]=value;
    else if (pia_control[port] & 4) pia_output[port]=value;
    else pia_direction[port]=value;

    if (reg==0) {
        z80_byte lines=pia_output[0] | (z80_byte)~pia_direction[0];
        fdc_run();
        select_drive(!(lines & 2) ? 0 : !(lines & 1) ? 1 : -1,(lines>>4) & 1);
        fdif_single_density=(lines>>5) & 1;
    }
}


//
// Memoria
//

//RAM de la interfaz en una direccion menor que 16384, o NULL
static z80_byte *ram_at(z80_int dir)
{
    switch (fdif_board) {
        case FDIF_PLUSD:
            return dir>=0x2000 ? &fdif_ram[dir & (FDIF_RAM_SIZE-1)] : NULL;
        case FDIF_DISCIPLE:
            return (dir>=0x2000)!=disciple_swap ? &fdif_ram[dir & (FDIF_RAM_SIZE-1)] : NULL;
        case FDIF_OPUS:
            return (dir & 0xF800)==0x2000 ? &fdif_ram[dir & (OPUS_RAM_SIZE-1)] : NULL;
        default:
            return NULL;
    }
}

//ROM, RAM y, sin efectos secundarios, los chips de la Opus
static z80_byte look_at(z80_int dir)
{
    z80_byte *ram=ram_at(dir);
    if (ram!=NULL) return *ram;
    if (fdif_board==FDIF_OPUS && dir>=0x2800) {
        if (dir>=0x3800) return 0xFF;
        if (dir>=0x3000) return pia_read(dir & 3);
        switch (dir & 3) {
            case 0:
                return fdc_read_status();
            case 1:
                return fdc_track;
            case 2:
                return fdc_sector;
            default:
                return fdc_data;
        }
    }
    return fdif_rom[dir & (FDIF_ROM_SIZE-1)];
}

//Solo consulta: el FDC debe ejecutarlo el hilo de la CPU, nunca desde aqui
void fdif_get_status(char *buffer)
{
    sprintf(buffer,"board=%s paged=%d drive=%d side=%d head=%d cmd=%02X status=%02X track=%d sector=%d data=%02X lost_data=%u ms=%llu",
        fdif_boards[fdif_board].id,fdif_active.v,fdif_drive+1,fdif_side,
        fdif_drive>=0 ? fdif_drives[fdif_drive].head : -1,
        fdc_command,fdc_read_status(),fdc_track,fdc_sector,fdc_data,fdif_lost_data_counter,fdif_now/FDIF_PS_MS);
}

static z80_byte fdif_peek_byte(z80_int dir,z80_byte value GCC_UNUSED)
{
    z80_byte previous=debug_nested_peek_byte_call_previous(fdif_nested_id_peek_byte,dir);
    if (!fdif_active.v || dir>=16384) return previous;
    if (fdif_board==FDIF_OPUS && (dir & 0xF800)==0x2800) {
        FDIF_LOCK();
        previous=fdc_read_register(dir & 3);
        FDIF_UNLOCK();
        return previous;
    }
    return look_at(dir);
}

static z80_byte fdif_peek_byte_no_time(z80_int dir,z80_byte value GCC_UNUSED)
{
    z80_byte previous=debug_nested_peek_byte_no_time_call_previous(fdif_nested_id_peek_byte_no_time,dir);
    if (fdif_active.v && dir<16384) return look_at(dir);
    return previous;
}

static z80_byte fdif_poke_byte(z80_int dir,z80_byte value)
{
    debug_nested_poke_byte_call_previous(fdif_nested_id_poke_byte,dir,value);
    if (!fdif_active.v || dir>=16384) return 0;

    z80_byte *ram=ram_at(dir);
    if (ram!=NULL) *ram=value;
    else if (fdif_board==FDIF_OPUS && dir>=0x2800 && dir<0x3800) {
        FDIF_LOCK();
        if (dir<0x3000) fdc_write_register(dir & 3,value);
        else pia_write(dir & 3,value);
        FDIF_UNLOCK();
    }
    return 0;
}

static z80_byte fdif_poke_byte_no_time(z80_int dir,z80_byte value)
{
    debug_nested_poke_byte_no_time_call_previous(fdif_nested_id_poke_byte_no_time,dir,value);
    if (fdif_active.v && dir<16384) {
        z80_byte *ram=ram_at(dir);
        if (ram!=NULL) *ram=value;
    }
    return 0;
}

//El opcode de esta direccion ya se lee de la interfaz
void fdif_pre_opcode_fetch(void)
{
    if (reg_pc>0x028E) return;
    if (fdif_board==FDIF_PLUSD) {
        if (reg_pc==0x0008 || reg_pc==0x003A || reg_pc==0x0066) fdif_active.v=1;
    }
    else if (fdif_board==FDIF_DISCIPLE) {
        if ((reg_pc==0x0001 || reg_pc==0x0008 || reg_pc==0x0066 || reg_pc==0x028E) && disciple_awake()) fdif_active.v=1;
        if (reg_pc==0x0066 && disciple_button) {
            disciple_button=0;
            puerto_65278 &=255-1;
            disciple_caps_until=fdif_now+100*FDIF_PS_MS;
        }
    }
}

//La ROM de la DISCiPLE ignora el pulsador si no se mantiene CAPS SHIFT, y al salir del menu no puede haber teclas pulsadas
void fdif_press_snapshot_button(void)
{
    if (fdif_board==FDIF_DISCIPLE) disciple_button=1;
    generate_nmi();
}

//El opcode de esta direccion aun viene de la memoria que habia
void fdif_post_opcode_fetch(void)
{
    if (fdif_board!=FDIF_OPUS) return;
    if (reg_pc==0x0008 || reg_pc==0x0048 || reg_pc==0x1708) fdif_active.v=1;
    else if (reg_pc==0x1748) fdif_active.v=0;
}

//Mantiene el reloj correcto (debe ver todos los frames), para el motor y genera la NMI de la Opus
static z80_byte fdif_core(z80_int dir GCC_UNUSED,z80_byte value GCC_UNUSED)
{
    debug_nested_core_call_previous(fdif_nested_id_core);
    fdif_update_clock();
    if (disciple_caps_until && fdif_now>=disciple_caps_until) {
        disciple_caps_until=0;
        puerto_65278 |=1;
    }
    if (fdc_motor && fdc_phase==P_IDLE && fdif_now>=fdc_motor_off) {
        FDIF_LOCK();
        fdc_run();
        FDIF_UNLOCK();
    }
    if (fdif_board==FDIF_OPUS) {
        if (fdc_busy && fdc_next<=fdif_now) {
            FDIF_LOCK();
            fdc_run();
            FDIF_UNLOCK();
        }
        if (fdc_drq_rising) {
            fdc_drq_rising=0;
            generate_nmi();
        }
    }
    return 0;
}

//La RAM conserva su contenido, como en las maquinas reales: el DOS sigue ahi despues de un reset
void fdif_reset(void)
{
    fdif_active.v=board_is_kdi();
    fdif_drive=(fdif_board==FDIF_DISCIPLE) ? 0 : -1;
    fdif_side=0;
    fdif_single_density=0;
    disciple_swap=0;
    memset(pia_output,0,sizeof(pia_output));
    memset(pia_direction,0,sizeof(pia_direction));
    memset(pia_control,0,sizeof(pia_control));
    fdif_last_t_estados=t_estados;
    disciple_ready=fdif_now+DISCIPLE_RESET_DELAY_US*(FDIF_PS_MS/1000);
    fdc_phase=P_IDLE;
    fdc_busy=0;
    fdc_drq=0;
    fdc_drq_rising=0;
    fdc_flags=0;
    fdc_type1=1;
    fdc_sector=1;
    fdc_motor_off=fdif_now;
}

static int fdif_load_rom(void)
{
    char *name=fdif_rom_file_name;
    FILE *f;
    int leidos=0;

    if (name[0]==0) open_sharedfile((char *)fdif_boards[fdif_board].rom_file,&f);
    else f=fopen(name,"rb");

    if (f!=NULL) {
        leidos=fread(fdif_rom,1,FDIF_ROM_SIZE,f);
        fclose(f);
    }
    if (leidos!=FDIF_ROM_SIZE) {
        debug_printf(VERBOSE_ERR,"Error reading the ROM of the floppy interface: 8 KB file %s",
            name[0] ? name : fdif_boards[fdif_board].rom_file);
        return 1;
    }
    return 0;
}

//Devuelve la placa con ese id, o -1
int fdif_find_board(char *id)
{
    int i;
    for (i=0;i<FDIF_TOTAL_BOARDS;i++) if (!strcasecmp(id,fdif_boards[i].id)) return i;
    return -1;
}

//Una ROM solo funciona con su propia placa: se vuelve a la de por defecto
void fdif_set_board(int board)
{
    int was_enabled=fdif_enabled.v;
    if (was_enabled) fdif_disable();
    fdif_board=board;
    fdif_rom_file_name[0]=0;
    if (was_enabled) fdif_enable();
}

//Tambien despues de un cambio de velocidad de la CPU, que pierde las funciones: la RAM (el DOS cargado), el paginado y el
//comando en curso del FDC se conservan
void fdif_restore_functions(void)
{
    fdif_nested_id_poke_byte=debug_nested_poke_byte_add(fdif_poke_byte,"Floppy interface poke_byte");
    fdif_nested_id_poke_byte_no_time=debug_nested_poke_byte_no_time_add(fdif_poke_byte_no_time,"Floppy interface poke_byte_no_time");
    fdif_nested_id_peek_byte=debug_nested_peek_byte_add(fdif_peek_byte,"Floppy interface peek_byte");
    fdif_nested_id_peek_byte_no_time=debug_nested_peek_byte_no_time_add(fdif_peek_byte_no_time,"Floppy interface peek_byte_no_time");
    fdif_nested_id_core=debug_nested_core_add(fdif_core,"Floppy interface core");

    fdif_enabled.v=1;
    fdif_last_t_estados=t_estados;
}

void fdif_enable(void)
{
    if (!MACHINE_IS_SPECTRUM || fdif_enabled.v) return;
    if (fdif_load_rom()) return;
    memset(fdif_ram,0,sizeof(fdif_ram));

    fdif_restore_functions();
    fdif_reset();
}

void fdif_disable(void)
{
    if (fdif_enabled.v==0) return;

    fdif_flush_contents_to_disk();
    debug_nested_poke_byte_del(fdif_nested_id_poke_byte);
    debug_nested_poke_byte_no_time_del(fdif_nested_id_poke_byte_no_time);
    debug_nested_peek_byte_del(fdif_nested_id_peek_byte);
    debug_nested_peek_byte_no_time_del(fdif_nested_id_peek_byte_no_time);
    debug_nested_core_del(fdif_nested_id_core);
    fdif_enabled.v=0;
    fdif_active.v=0;
}
