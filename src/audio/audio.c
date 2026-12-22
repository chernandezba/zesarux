/*
    ZEsarUX  ZX Second-Emulator And Released for UniX
    Copyright (C) 2013 Cesar Hernandez Bano

    This file is part of ZEsarUX.

    ZEsarUX is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.

*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "cpu.h"
#include "start.h"
#include "audio.h"
#include "debug.h"
#include "screen.h"
#include "utils.h"
#include "utils_math.h"
#include "zx8081.h"
#include "jupiterace.h"
#include "autoselectoptions.h"
#include "operaciones.h"
#include "cpc.h"
#include "settings.h"
#include "audio_sine_table.h"
#include "ay38912.h"
#include "msx.h"
#include "svi.h"
#include "sn76489an.h"
#include "ql_i8049.h"
#include "compileoptions.h"
#include "zvfs.h"
#include "menu_filesel.h"
#include "atomic.h"
#include "menu_items.h"
#include "timer.h"
#include "zeng_online_client.h"
#include "audio_ayplayer.h"

#include "audionull.h"

#ifdef USE_SNDFILE
	#include <sndfile.h>
#endif

#ifdef COMPILE_ALSA
#include "audioalsa.h"
#endif

#ifdef COMPILE_COREAUDIO
#include "audiocoreaudio.h"
#endif

//Para rutinas midi windows que hay aqui
#ifdef MINGW
#include <windows.h>
#include <mmsystem.h>
#endif

//Si se usa audio sdl2. para workaround con el detector de silencio, que genera zumbido con sdl2
//Esta a 0 inicialmente. Si se usa sdl2, se pondra a 1, y ya no se pondra a 0 hasta no salir del emulador
//esto solo afecta si cambiamos driver audio en caliente de sdl2 a otro, no saltara el detector de silencio
int audio_using_sdl2=0;

char *audio_buffer_one;
char *audio_buffer_two;
//char audio_buffer_oneandtwo[AUDIO_BUFFER_SIZE*2];

//con stereo, cada posicion par, contiene canal izquierdo. Posicion impar, canal derecho
char audio_buffer_one_assigned[AUDIO_BUFFER_SIZE*2];  //Doble porque es estereo
char audio_buffer_two_assigned[AUDIO_BUFFER_SIZE*2];  //Doble porque es estereo

//Renombro variable a _new_ para corregir un error de código
char audio_new_driver_name[100];

//Si el driver de audio soporta stereo. En teoria lo soportan todos, se pone de momento como transicion
//del sistema mono a stereo, hasta que no esten todos los drivers
//z80_bit audio_driver_accepts_stereo={0};

z80_bit silence_detector_setting={0};

//Rutinas de audio
int (*audio_init) (void);
int (*audio_thread_finish) (void);
void (*audio_end) (void);
void (*audio_send_frame) (char *buffer);
void (*audio_get_buffer_info) (int *buffer_size,int *current_size);
int (*audio_can_record_input) (void);
void (*audio_start_record_input) (void);
void (*audio_stop_record_input) (void);


int audio_is_recording_input=0;

//Indica que el thread de timer solo dara como valida ese sync de timer cuando tambien haya llegado la interrupcion del callback de lectura audio
//int timer_thread_syncs_with_audio_input_interrupt=0;

//Tamanyo de fifo. Es un multiplicador de AUDIO_BUFFER_SIZE
//int audiorecord_input_fifo_buffer_size_multiplier=2;
int audiorecord_input_return_fifo_total_size(void)
{
  return AUDIO_RECORD_BUFFER_FIFO_SIZE;
}


//nuestra FIFO de lectura de audio por input buffer. Para guardar 5 segundos
char audiorecord_input_fifo_buffer[AUDIO_RECORD_BUFFER_FIFO_SIZE];


int audiorecord_input_fifo_write_position=0;
int audiorecord_input_fifo_read_position=0;

z_atomic_semaphore semaphore_audiorecord_fifo;

void audiorecord_semaphore_init(void)
{
    z_atomic_reset(&semaphore_audiorecord_fifo);
}

void audiodriver_record_obtain_lock(void)
{
    //Obtener lock
	while(z_atomic_test_and_set(&semaphore_audiorecord_fifo)) {
	    //printf("Esperando a liberar lock en audiorecord_input_fifo_read/write\n");
	}
}

void audiodriver_record_free_lock(void)
{
    z_atomic_reset(&semaphore_audiorecord_fifo);
}

void audiorecord_input_empty_buffer(void)
{
  debug_printf(VERBOSE_DEBUG,"Emptying External Audio Source FIFO buffer");
  audiorecord_input_fifo_write_position=0;
  audiorecord_input_fifo_read_position=0;

}

void audiorecord_input_empty_buffer_with_lock(void)
{

    audiodriver_record_obtain_lock();

    audiorecord_input_empty_buffer();

    audiodriver_record_free_lock();

}


//retorna numero de elementos en la fifo
int audiorecord_input_fifo_return_size(void)
{
	//si write es mayor o igual (caso normal)
	if (audiorecord_input_fifo_write_position>=audiorecord_input_fifo_read_position) return audiorecord_input_fifo_write_position-audiorecord_input_fifo_read_position;

	else {
		//write es menor, cosa que quiere decir que hemos dado la vuelta
		return (audiorecord_input_return_fifo_total_size()-audiorecord_input_fifo_read_position)+audiorecord_input_fifo_write_position;
	}
}

void audiorecord_input_get_buffer_info (int *buffer_size,int *current_size)
{
  *buffer_size=audiorecord_input_return_fifo_total_size();
  *current_size=audiorecord_input_fifo_return_size();
}

//retornar siguiente valor para indice. normalmente +1 a no ser que se de la vuelta
int audiorecord_input_fifo_next_index(int v)
{
	v=v+1;
	if (v==audiorecord_input_return_fifo_total_size()) v=0;

	return v;
}



void audiodriver_start_record_input(void)
{
    audiorecord_semaphore_init();
    audio_start_record_input();
}



//Funcion para variar el buffer si es posible
//Si buffer esta a mas de la mitad y tiene silencio (mismo valor), vaciarlo
//Si el buffer tiene un valor fijo en todo buffer, no tiene sentido a nivel de lectura, al menos desde el spectrum para cargar de cinta,
//eso significaria seguramente que la cinta esta parada o esta en una zona de silencio o el volumen es muy bajo

//Esto sucede cuando el ritmo de lectura de datos es mas rapido que como se lee (se lee del core emulado),
//y esto puede pasar porque el timer del core no sea del todo preciso, o por ejemplo al abrir el menu
//hay unos instantes en que la cpu no está emulando y por tanto el buffer se llena algo mas

//Nota: Si en cambio el bufer siempre estuviera vacio significaria que la emulacion va mas rapida de lo normal y por tanto
//mas rapida que como se lee sonido en el buffer; en ese caso quiza se podria corregir reduciendo la velocidad de emulacion
//en settings->hardware->emulator speed
void audiorecord_empty_fifo_if_silence(void)
{
    int total_size=audiorecord_input_return_fifo_total_size();
    int longitud_actual=audiorecord_input_fifo_return_size();

    //Ejecutar esto si hay mas del 50% en el buffer
    if (longitud_actual<total_size/2) return;

    debug_printf (VERBOSE_DEBUG,"Checking if we can empty the External Audio Source buffer if contains empty data");

    audiodriver_record_obtain_lock();

    int posicion_lectura=audiorecord_input_fifo_read_position;

    char valor_inicial_leido;

    valor_inicial_leido=audiorecord_input_fifo_buffer[posicion_lectura];



	for (;longitud_actual>0;longitud_actual--) {

        if (audiorecord_input_fifo_buffer[posicion_lectura]!=valor_inicial_leido) {
            //printf("audio buffer has different data\n");
            audiodriver_record_free_lock();
            return;
        }

        posicion_lectura=audiorecord_input_fifo_next_index(posicion_lectura);

    }

    debug_printf (VERBOSE_DEBUG,"Emptying the the External Audio Source buffer because if contains empty data");
    audiorecord_input_empty_buffer();
    audiodriver_record_free_lock();
}



int audiorecord_input_fifo_write_one_byte(char dato)
{

    audiodriver_record_obtain_lock();

		//Si la fifo esta llena, descartar la muestra mas antigua en
		//vez de la nueva: la antigua es latencia acumulada (silencio
		//o nivel en reposo), mientras que descartar la nueva borra
		//un trozo de la senal actual, por ejemplo 100 ms de un
		//trama MIC/EAR entre dos Spectrums, que en hardware real
		//con un cable nunca desaparece
		if (audiorecord_input_fifo_next_index(audiorecord_input_fifo_write_position)==audiorecord_input_fifo_read_position) {
			audiorecord_input_fifo_read_position=audiorecord_input_fifo_next_index(audiorecord_input_fifo_read_position);
		}

		audiorecord_input_fifo_buffer[audiorecord_input_fifo_write_position]=dato;
		audiorecord_input_fifo_write_position=audiorecord_input_fifo_next_index(audiorecord_input_fifo_write_position);

    audiodriver_record_free_lock();
    return 0;
}

//Dice si ya hemos alertado al usuario con una ventana de error, decirle solo 1 vez
int audiorecord_avisado_fifo_llena=0;

//Flag que se activa siempre que este llena, este flag solo lo resetea en principio desde la ventana de external audio source
int audiorecord_last_write_full=0;


//
//Inicio sección para grabación a disco de sonido capturado
//

int audiorecord_input_write_to_disk_enabled=0;

char audiorecord_input_write_to_disk_file_name[PATH_MAX]="";

//Input sample es AUDIO_RECORD_FREQUENCY


//Output sample freq
int audiorecord_input_write_to_disk_output_freq=15600;

//Contador para poder hacer resampling
int audiorecord_input_write_to_disk_output_counter=0;

//Temporal para abrir el archivo sobre la marcha
//int audiorecord_input_write_to_disk_file_opened=0;

FILE *ptr_audiorecord_input_write_to_disk;


#define AUDIO_RECORD_WRITE_DISK_OUTPUT_BUFFER 1024

//posicion en el buffer de salida
int audiorecord_input_write_to_disk_output_buffer_pos=0;

//buffer de escritura, para no escribir byte a byte
z80_byte audiorecord_input_write_to_disk_mem_buffer[AUDIO_RECORD_WRITE_DISK_OUTPUT_BUFFER];

#define AUDIORECORD_WRITE_DISK_FILE_TYPE_RAW 0
#define AUDIORECORD_WRITE_DISK_FILE_TYPE_WAV 1

int audiorecord_input_write_to_disk_file_type=AUDIORECORD_WRITE_DISK_FILE_TYPE_RAW;


#ifdef USE_SNDFILE

SF_INFO audiorecord_input_write_to_disk_wav_info;
SNDFILE *audiorecord_input_write_to_disk_output_wavfile;


void audiorecord_input_write_to_disk_send_frame_wav(void)
{

        sf_write_raw(audiorecord_input_write_to_disk_output_wavfile,audiorecord_input_write_to_disk_mem_buffer,AUDIO_RECORD_WRITE_DISK_OUTPUT_BUFFER);
}

void audiorecord_input_write_to_disk_enable_capture_wav(void)
{


	audiorecord_input_write_to_disk_wav_info.format=SF_FORMAT_WAV | SF_FORMAT_PCM_U8;
	audiorecord_input_write_to_disk_wav_info.samplerate=audiorecord_input_write_to_disk_output_freq;
	audiorecord_input_write_to_disk_wav_info.channels=1;
	audiorecord_input_write_to_disk_wav_info.frames= 123456789 ; /* Wrong length. Library should correct this on sf_close. */


	// open output file
	audiorecord_input_write_to_disk_output_wavfile = sf_open(audiorecord_input_write_to_disk_file_name, SFM_WRITE, &audiorecord_input_write_to_disk_wav_info);

	//printf ("open wav\n");

	if (audiorecord_input_write_to_disk_output_wavfile==NULL) {
		debug_printf (VERBOSE_ERR,"Failed with error: %s",sf_strerror(NULL));
		return;
	}

    audiorecord_input_write_to_disk_enabled=1;
    audiorecord_input_write_to_disk_output_buffer_pos=0;


}




#endif



void audiorecord_input_write_to_disk_enable_capture(void)
{

    if (!util_compare_file_extension(audiorecord_input_write_to_disk_file_name,"wav")) {
#ifdef USE_SNDFILE
        audiorecord_input_write_to_disk_file_type=AUDIORECORD_WRITE_DISK_FILE_TYPE_WAV;
        audiorecord_input_write_to_disk_enable_capture_wav();
#else
        debug_printf(VERBOSE_ERR,"ZEsarUX is not compiled with libsndfile support");
#endif
    }

    else {
        audiorecord_input_write_to_disk_file_type=AUDIORECORD_WRITE_DISK_FILE_TYPE_RAW;
        ptr_audiorecord_input_write_to_disk=fopen(audiorecord_input_write_to_disk_file_name,"wb");
        if (!ptr_audiorecord_input_write_to_disk) {
            debug_printf(VERBOSE_ERR,"Unable to open file output %s",audiorecord_input_write_to_disk_file_name);
            return;
        }

        audiorecord_input_write_to_disk_enabled=1;
        audiorecord_input_write_to_disk_output_buffer_pos=0;

    }

}

void audiorecord_input_write_to_disk_disable_capture(void)
{
    if (audiorecord_input_write_to_disk_enabled) {


#ifdef USE_SNDFILE

        if (audiorecord_input_write_to_disk_file_type==AUDIORECORD_WRITE_DISK_FILE_TYPE_WAV) {
            //escribir lo que haya leido del trozo del buffer
            sf_write_raw(audiorecord_input_write_to_disk_output_wavfile,audiorecord_input_write_to_disk_mem_buffer,audiorecord_input_write_to_disk_output_buffer_pos);

            sf_close(audiorecord_input_write_to_disk_output_wavfile);
        }

#endif

        if (audiorecord_input_write_to_disk_file_type==AUDIORECORD_WRITE_DISK_FILE_TYPE_RAW) {
            //escribir lo que haya leido del trozo del buffer
            fwrite(audiorecord_input_write_to_disk_mem_buffer, 1, audiorecord_input_write_to_disk_output_buffer_pos, ptr_audiorecord_input_write_to_disk);

            fclose(ptr_audiorecord_input_write_to_disk);
        }


        audiorecord_input_write_to_disk_enabled=0;

    }

}

//Retornar minutos y segundos escritos del archivo
//Nota: esto es exacto para un archivo en crudo. Pero para un wav no es preciso, aunque sirve como aproximado
void audiorecord_input_write_to_disk_time_size(int *minutos,int *segundos)
{

    //por si acaso
    *minutos=0;
    *segundos=0;

    if (audiorecord_input_write_to_disk_enabled) {
        if (si_existe_archivo(audiorecord_input_write_to_disk_file_name)) {
            long long tamanyo=get_file_size(audiorecord_input_write_to_disk_file_name);
            *minutos=tamanyo/audiorecord_input_write_to_disk_output_freq/60;
            *segundos=(tamanyo/audiorecord_input_write_to_disk_output_freq) % 60;
        }
    }
}

//Retornar tamanyo archivo
long long audiorecord_input_write_to_disk_total_size(void)
{

    //por si acaso
    long long tamanyo=0;

    if (audiorecord_input_write_to_disk_enabled) {
        if (si_existe_archivo(audiorecord_input_write_to_disk_file_name)) {
            tamanyo=get_file_size(audiorecord_input_write_to_disk_file_name);
        }
    }

    return tamanyo;
}

void audiorecord_input_write_to_disk_save_byte(z80_byte valor_escribir)
{

    //escribir byte en archivo. En bloques de 1KB
    audiorecord_input_write_to_disk_mem_buffer[audiorecord_input_write_to_disk_output_buffer_pos++]=valor_escribir;

    if (audiorecord_input_write_to_disk_output_buffer_pos>=AUDIO_RECORD_WRITE_DISK_OUTPUT_BUFFER) {
        audiorecord_input_write_to_disk_output_buffer_pos=0;

        //flush a disco
        if (audiorecord_input_write_to_disk_file_type==AUDIORECORD_WRITE_DISK_FILE_TYPE_RAW) {
            fwrite(audiorecord_input_write_to_disk_mem_buffer, 1, AUDIO_RECORD_WRITE_DISK_OUTPUT_BUFFER, ptr_audiorecord_input_write_to_disk);
        }

#ifdef USE_SNDFILE
        if (audiorecord_input_write_to_disk_file_type==AUDIORECORD_WRITE_DISK_FILE_TYPE_WAV) {
            audiorecord_input_write_to_disk_send_frame_wav();
        }
#endif

    }
}

void audiorecord_input_write_to_disk_one_byte(char valor_escribir)
{
    //Convertir primero a unsigned
    int valor_unsigned=128+valor_escribir;

    //Hacer resampling
    audiorecord_input_write_to_disk_output_counter +=audiorecord_input_write_to_disk_output_freq;
    //printf("Llamado\n");

    while (audiorecord_input_write_to_disk_output_counter>=AUDIO_RECORD_FREQUENCY) {
        //escribir a disco
        audiorecord_input_write_to_disk_save_byte(valor_unsigned);
        //printf("Escrito byte\n");

        audiorecord_input_write_to_disk_output_counter -=AUDIO_RECORD_FREQUENCY;
    }

}

void audiorecord_input_write_to_disk(char *origen,int longitud)
{
    if (!audiorecord_input_write_to_disk_enabled) return;

    for (;longitud>0;longitud--) {

        char valor_escribir=*origen;

        audiorecord_input_write_to_disk_one_byte(valor_escribir);

        origen++;

    }

}


//
//Fin sección para grabación a disco de sonido capturado
//


//escribir datos en la fifo
//Retorna no 0 si fifo llena
int audiorecord_input_fifo_write(char *origen,int longitud)
{

    audiorecord_input_write_to_disk(origen,longitud);

	for (;longitud>0;longitud--) {

        char valor_escribir=*origen;


        if (audiorecord_input_fifo_write_one_byte(valor_escribir)) {

            //Le pone el contador de segundos para saber la ventana de external audio source cuando ha avisado
            //y resetear el flag si conviene
            audiorecord_last_write_full=contador_segundo_infinito;
            if (!audiorecord_avisado_fifo_llena) {
                audiorecord_avisado_fifo_llena=1;
                int miliseconds_lost=(1000*longitud)/AUDIO_RECORD_FREQUENCY;
                debug_printf(VERBOSE_ERR,"External Audio Source buffer is full, a fragment of %d ms has been lost",
                    miliseconds_lost);
            }

            return 1;
        }

        menu_realtape_record_input_write_byte(valor_escribir);

		//ver si la escritura alcanza la lectura. en ese caso, error
		/*if (audiorecord_input_fifo_next_index(audiorecord_input_fifo_write_position)==audiorecord_input_fifo_read_position) {
			debug_printf (VERBOSE_DEBUG,"External Audio Source FIFO buffer full");

			return 1;
		}*/



        origen++;

	}

    audiorecord_empty_fifo_if_silence();
    return 0;
}



/*int audiorecord_input_fifo_write(char *origen,int longitud)
{
    //Obtener lock
	audiodriver_record_obtain_lock();

    int retorno=audiorecord_input_fifo_write_nolock(origen,longitud);

    //Liberar lock
    audiodriver_record_free_lock();
    return retorno;

}*/


char audiorecord_input_fifo_read_one_byte(void)
{
    //Ultima muestra leida: si la fifo se vacia (la emulacion ejecuta
    //a rafagas y consume mas rapido de lo que llega el audio en
    //tiempo real) hay que mantener el nivel, como haria el nodo
    //analogico real; devolver 0 fragmentaba los pulsos EAR
    static char ultimo_valor_leido=0;

    //Si la fifo esta vacia, esperar a que llegue audio real en
    //vez de inventar nivel: en hardware real el reloj del
    //Spectrum receptor y la senal EAR del cable avanzan a la
    //vez; ejecutar a rafagas consumiendo muestras que aun no
    //han llegado estira/comprime los pulsos de cinta y rompe
    //la sincronia del piloto LD-BYTES. Esperar sincroniza el
    //tiempo emulado con el reloj de audio, como el cristal.
    {
        int espera;
        for (espera=0;espera<500;espera++) {
            audiodriver_record_obtain_lock();
            if (audiorecord_input_fifo_return_size()!=0) break;
            audiodriver_record_free_lock();
            struct timespec pausa={0,100000};
            nanosleep(&pausa,NULL);
        }
        if (espera>=500) {
            audiodriver_record_free_lock();
            return ultimo_valor_leido;
        }
    }


        char valor_leido=audiorecord_input_fifo_buffer[audiorecord_input_fifo_read_position];
        ultimo_valor_leido=valor_leido;

        //*destino++=audiorecord_input_fifo_buffer[audiorecord_input_fifo_read_position];
        audiorecord_input_fifo_read_position=audiorecord_input_fifo_next_index(audiorecord_input_fifo_read_position);

        audiodriver_record_free_lock();
        return valor_leido;

}

//leer datos de la fifo
//void audiorecord_input_fifo_read(char *destino,int longitud)
void audiorecord_input_fifo_read(char *destino,int longitud)
{
	for (;longitud>0;longitud--) {

        /*if (audiorecord_input_fifo_return_size()==0) {
                //debug_printf (VERBOSE_INFO,"audiorecord_input FIFO empty");
                //printf ("audiorecord_input FIFO empty\n");
                return;
        }*/

        *destino++=audiorecord_input_fifo_read_one_byte();

        //*destino++=audiorecord_input_fifo_buffer[audiorecord_input_fifo_read_position];
        //audiorecord_input_fifo_read_position=audiorecord_input_fifo_next_index(audiorecord_input_fifo_read_position);

    }
}

/*void audiorecord_input_fifo_read(char *destino,int longitud)
{
    //Obtener lock
	audiodriver_record_obtain_lock();

    audiorecord_input_fifo_read_nolock(destino,longitud);

    //Liberar lock
    audiodriver_record_free_lock();
}*/

char audio_last_record_input_sample=0;

void audio_read_sample_audio_input(void)
{
    if (audio_can_record_input()) {
        if (audio_is_recording_input) {
            audiorecord_input_fifo_read(&audio_last_record_input_sample,1);
        }
    }
}

void external_audio_source_print_footer(void)
{
    if (!audio_can_record_input() || !audio_is_recording_input) return;


    //Record audio buffer
    int tamanyo_buffer_audio,posicion_buffer_audio;
    //audio_get_buffer_info(&tamanyo_buffer_audio,&posicion_buffer_audio);
    tamanyo_buffer_audio=audiorecord_input_return_fifo_total_size();
    posicion_buffer_audio=audiorecord_input_fifo_return_size();

    int perc_audio;


    if (tamanyo_buffer_audio==0) {
        perc_audio=0;
    }

    else {
        perc_audio=(posicion_buffer_audio*100)/tamanyo_buffer_audio;
    }


    char texto_buffer[100];


    if (audiorecord_last_write_full) {
                            // 01234567890123456789012345678901
        sprintf (texto_buffer,"Ext Audio Enabled. Buffer: FULL!");

        //Resetear el aviso de lleno si ha pasado 2 segundos
        if (contador_segundo_infinito-audiorecord_last_write_full>1000*2) {
            //printf("Resetear . contador segundo %d last %d\n",contador_segundo_infinito,audiorecord_last_write_full);
            audiorecord_last_write_full=0;
        }

    }

    else {
                            // 01234567890123456789012345678901
        sprintf (texto_buffer,"Ext Audio Enabled. Buffer: %3d%%",perc_audio);
    }

	//color inverso
	menu_putstring_footer(0,2,texto_buffer,WINDOW_FOOTER_PAPER,WINDOW_FOOTER_INK);


}


//en porcentaje
int audiovolume=100;

//Indica si esta activo que cuando se llena una fifo de driver de sonido, no se debe reiniciar
z80_bit audio_noreset_audiobuffer_full={0};

//Frecuencia teniendo en cuenta la velocidad de la cpu. inicializado a frecuencia normal
int frecuencia_sonido_variable=FRECUENCIA_CONSTANTE_NORMAL_SONIDO;



//Valor del sample de sonido que se envia cada vez. Usado en cada core_
char audio_valor_enviar_sonido;
//int audio_valor_enviar_sonido;

char audio_valor_enviar_sonido_izquierdo;
char audio_valor_enviar_sonido_derecho;


z80_byte audiodac_last_value_data;

z80_bit audiodac_enabled={0};

//z80_int audiodac_port=0xDF; //Por defecto puerto specdrum

int audiodac_selected_type=0;

/*
Para el generador de tonos, usado en testeo. Posibles valores:
0: desactivado
1: generamos valor maximo (127)
2: generamos valor minimo (-128)
3: conmutamos entre valor maximo y minimo cada 50 Hz
*/
int audio_tone_generator=0;
char audio_tone_generator_last=-127;

char audio_tone_generator_get(void)
{
	switch (audio_tone_generator) {
		case 1:
			return 127;
		break;

		case 2:
			return -128;
		break;

		case 3:
			return audio_tone_generator_last;
		break;
	}

	//no se deberia llegar aqui
	return 0;
}


void audio_set_driver_name(char *nombre)
{
	strcpy(audio_new_driver_name,nombre);
}


audiodac_type audiodac_types[MAX_AUDIODAC_TYPES]={
	{"Specdrum",0xDF},
	{"Covox Pentagon",0xFB},
	{"Covox Scorpion",0xDD},
	{"GS Covox",0xB3},
	{"Custom",0}
};

void audiodac_print_types(void)
{
	int i;
	for (i=0;i<MAX_AUDIODAC_TYPES;i++) printf ("\"%s\" ",audiodac_types[i].name);
}

//Retorna 0 si error
int audiodac_set_type(char *texto)
{
	int i;
	for (i=0;i<MAX_AUDIODAC_TYPES;i++) {
		if (!strcasecmp(texto,audiodac_types[i].name)) {
			audiodac_selected_type=i;
			return 1;
		}
	}

	return 0;

}

void audiodac_set_custom_port(z80_byte valor)
{
	audiodac_types[MAX_AUDIODAC_TYPES-1].port=valor;
	audiodac_selected_type=MAX_AUDIODAC_TYPES-1;
}

/*
http://velesoft.speccy.cz/da_for_zx-cz.htm

STEREO COVOX PORTS
 #0F = channel 1
 #4F = channel 2
 STEREO COVOX PORTS  - SPRINTER 2000
 #FB = channel 1
 #4F = channel 2
 STEREO COVOX PORTS  - PROFI
 #3F = left channel
 #5F = right channel
 #7F = 8255 control register ( out value #80)





 COVOX PORTS

 computer

port

 Pentagon/ATM
 ZS Scorpion/ZX Profi
 ZX Profi
 GS COVOX	#FB
#DD
#BB55
#B3


Česká varianta s 8255(UR-4)

V ČR je nejrozšířenější varianta tříkanálového převodníku připojeného k interface UR-4(PIO). Všechny tři převodníky jsou připojeny přímo na výstupy bran A,B,C obvodu 8255 v UR-4. Stereo výstup je zapojený jako ACB stereo, podobně jako u Melodiku.

 PORTY
  #1F = channel A
 #3F = channel B
 #5F = channel C
 #7F = 8255 control register (out value #80)


 */




//apunta al buffer de audio activo para llenar
char *audio_buffer=NULL;
//apunta al buffer de audio activo para reproducir. se usa en audiodsp y audioalsa con phtreads
char *audio_buffer_playback;

//apunta a la posicion dentro del buffer de audio activo
int audio_buffer_indice=0;

//indica 0 o 1 segun el buffer de audio activo
z80_bit audio_buffer_switch;

//Bit a enviar al altavoz (0 o 1) para zx8081
z80_bit bit_salida_sonido_zx8081;

//Valor del ultimo altavoz para spectrum
char value_beeper=0;

//Ultimo valor (bits 3 y 4 solo significativos) del puerto 254 enviado
z80_byte ultimo_altavoz;

//Contador del modo silencio
//Se incrementa cada interrupcion 1/50
//Se pone a 0 cada vez que se envia out por el puerto 211
//Si el valor es SILENCE_DETECTION_MAX, no se envia audio
int silence_detection_counter=0;

z80_bit beeper_enabled={1};


//Si la salida a la tarjeta de sonido solo tiene dos valores: 0 o 1 (+127 o -128 realmente)
z80_bit audio_resample_1bit={0};

z80_bit audio_nagra_effect={0};

//Similar a silence_detection_counter pero solo para operaciones del beeper
int beeper_silence_detection_counter=0;


//decir que el thread de sonido debe enviar audio o no
z80_bit audio_playing;



//aofile
FILE *ptr_aofile;
char *aofilename;

z80_bit aofile_inserted;

//este valor lo alteramos al simular sonido de carga del zx8081
int amplitud_speaker_actual_zx8081=AMPLITUD_BEEPER;

//msx
int amplitud_speaker_actual_msx=AMPLITUD_BEEPER;


//svi
int amplitud_speaker_actual_svi=AMPLITUD_BEEPER;

char *aofile_buffer;

int aofile_type;

//Para sonido beeper mas real
//contiene valor normal (con rango de char -127...+128) o 65535 si no esta inicializado
int buffer_beeper[MAX_BEEPER_ARRAY_LENGTH];
int beeper_real_enabled=1;


//Setting para drivers onebitspeaker. Lo pongo aquí asi es una variable siempre compilada, y se puede tener un setting
//de linea de comandos, aunque no esté compilado
int audioonebitspeaker_intensive_cpu_usage=0;

//Para filtro agudos
int audioonebitspeaker_agudo_filtro=0;
int audioonebitspeaker_agudo_filtro_limite=3;

#ifdef EMULATE_RASPBERRY
    //En raspberry por defecto es altavoz gpio
    int audioonebitspeaker_tipo_altavoz=TIPO_ALTAVOZ_ONEBITSPEAKER_RPI_GPIO;
#else
    int audioonebitspeaker_tipo_altavoz=TIPO_ALTAVOZ_ONEBITSPEAKER_PCSPEAKER;
#endif

int audioonebitspeaker_rpi_gpio_pin=22;

//Tiempo de espera en microsegundos entre cada envio de byte de audio
//int audioonebitspeaker_tiempo_espera=8;


//Listado de instrumentos midi

char *midi_instrument_list[128]={
"1 Acoustic Grand Piano",
"2 Bright Acoustic Piano",
"3 Electric Grand Piano",
"4 Honky-tonk Piano",
"5 Electric Piano 1",
"6 Electric Piano 2",
"7 Harpsichord",
"8 Clavinet",
"9 Celesta",
"10 Glockenspiel",
"11 Music Box",
"12 Vibraphone",
"13 Marimba",
"14 Xylophone",
"15 Tubular Bells",
"16 Dulcimer",
"17 Drawbar Organ",
"18 Percussive Organ",
"19 Rock Organ",
"20 Church Organ",
"21 Reed Organ",
"22 Accordion",
"23 Harmonica",
"24 Tango Accordion",
"25 Acoustic Guitar (nylon)",
"26 Acoustic Guitar (steel)",
"27 Electric Guitar (jazz)",
"28 Electric Guitar (clean)",
"29 Electric Guitar (muted)",
"30 Overdriven Guitar",
"31 Distortion Guitar",
"32 Guitar harmonics",
"33 Acoustic Bass",
"34 Electric Bass (finger)",
"35 Electric Bass (pick)",
"36 Fretless Bass",
"37 Slap Bass 1",
"38 Slap Bass 2",
"39 Synth Bass 1",
"40 Synth Bass 2",
"41 Violin",
"42 Viola",
"43 Cello",
"44 Contrabass",
"45 Tremolo Strings",
"46 Pizzicato Strings",
"47 Orchestral Harp",
"48 Timpani",
"49 String Ensemble 1",
"50 String Ensemble 2",
"51 Synth Strings 1",
"52 Synth Strings 2",
"53 Choir Aahs",
"54 Voice Oohs",
"55 Synth Voice",
"56 Orchestra Hit",
"57 Trumpet",
"58 Trombone",
"59 Tuba",
"60 Muted Trumpet",
"61 French Horn",
"62 Brass Section",
"63 Synth Brass 1",
"64 Synth Brass 2",
"65 Soprano Sax",
"66 Alto Sax",
"67 Tenor Sax",
"68 Baritone Sax",
"69 Oboe",
"70 English Horn",
"71 Bassoon",
"72 Clarinet",
"73 Piccolo",
"74 Flute",
"75 Recorder",
"76 Pan Flute",
"77 Blown Bottle",
"78 Shakuhachi",
"79 Whistle",
"80 Ocarina",
"81 Lead 1 (square)",
"82 Lead 2 (sawtooth)",
"83 Lead 3 (calliope)",
"84 Lead 4 (chiff)",
"85 Lead 5 (charang)",
"86 Lead 6 (voice)",
"87 Lead 7 (fifths)",
"88 Lead 8 (bass + lead)",
"89 Pad 1 (new age)",
"90 Pad 2 (warm)",
"91 Pad 3 (polysynth)",
"92 Pad 4 (choir)",
"93 Pad 5 (bowed)",
"94 Pad 6 (metallic)",
"95 Pad 7 (halo)",
"96 Pad 8 (sweep)",
"97 FX 1 (rain)",
"98 FX 2 (soundtrack)",
"99 FX 3 (crystal)",
"100 FX 4 (atmosphere)",
"101 FX 5 (brightness)",
"102 FX 6 (goblins)",
"103 FX 7 (echoes)",
"104 FX 8 (sci-fi)",
"105 Sitar",
"106 Banjo",
"107 Shamisen",
"108 Koto",
"109 Kalimba",
"110 Bag pipe",
"111 Fiddle",
"112 Shanai",
"113 Tinkle Bell",
"114 Agogo",
"115 Steel Drums",
"116 Woodblock",
"117 Taiko Drum",
"118 Melodic Tom",
"119 Synth Drum",
"120 Reverse Cymbal",
"121 Guitar Fret Noise",
"122 Breath Noise",
"123 Seashore",
"124 Bird Tweet",
"125 Telephone Ring",
"126 Helicopter",
"127 Applause",
"128 Gunshot"
};


#ifdef USE_SNDFILE

SF_INFO info;
SNDFILE *output_wavfile;


void aofile_send_frame_wav(char *buffer)
{

        sf_write_raw(output_wavfile,(const short *)buffer,AUDIO_BUFFER_SIZE*2); //*2 porque es stereo
}

void init_aofile_wav(void)
{


	info.format=SF_FORMAT_WAV | SF_FORMAT_PCM_U8;
	info.samplerate=FRECUENCIA_SONIDO;
	info.channels=2;
	info.frames= 123456789 ; /* Wrong length. Library should correct this on sf_close. */


	// open output file
	output_wavfile = sf_open(aofilename, SFM_WRITE, &info);

	//printf ("open wav\n");

	if (output_wavfile==NULL) {
		debug_printf (VERBOSE_ERR,"Failed with error: %s",sf_strerror(NULL));
		aofile_inserted.v=0;
		return;
	}


}
#endif






void init_aofile(void)
{

		//por defecto
		aofile_type=AOFILE_TYPE_RAW;

		//debug_printf (VERBOSE_INFO,"Initializing Audio Output File");
		if (!util_compare_file_extension(aofilename,"wav")) {
#ifdef USE_SNDFILE
			debug_printf (VERBOSE_INFO,"Output file is wav file");
			aofile_type=AOFILE_TYPE_WAV;
			init_aofile_wav();

			sprintf(last_message_helper_aofile_vofile_file_format,"Writing audio output file, format wav, %dHz, 8 bit, unsigned, 2 channels",FRECUENCIA_SONIDO);
			debug_printf(VERBOSE_INFO,"%s",last_message_helper_aofile_vofile_file_format);
#else
			debug_printf (VERBOSE_ERR,"Output file is wav file but sndfile support is not compiled");
			aofile_inserted.v=0;
			return;

#endif


		}

		if (aofile_type==AOFILE_TYPE_RAW) {

	                ptr_aofile=fopen(aofilename,"wb");
			//printf ("ptr_aofile: %p\n",ptr_aofile);


	                if (!ptr_aofile)
        	        {
                	        debug_printf(VERBOSE_ERR,"Unable to create aofile %s",aofilename);
				aofilename=NULL;
				aofile_inserted.v=0;
				return;
                	}

			sprintf(last_message_helper_aofile_vofile_file_format,"Writing audio output file, format raw, %dHz, 8 bit, unsigned, 1 channel",FRECUENCIA_SONIDO);
			debug_printf(VERBOSE_INFO,"%s",last_message_helper_aofile_vofile_file_format);

		}

        aofile_buffer=malloc(AUDIO_BUFFER_SIZE*2); //*2 porque es stereo en wav. en rwa, es mono (usara la mitad del buffer)
        if (aofile_buffer==NULL) {
                cpu_panic("Error allocating audio output buffer");
        }


	aofile_inserted.v=1;




	print_helper_aofile_vofile();


	//se puede convertir con sox mediante: sox  -t .raw -r 15600 -b 8 -e unsigned -c 2 archivo.raw archivo.wav

}

void close_aofile(void)
{

	if (aofile_inserted.v==0) {
		debug_printf (VERBOSE_INFO,"Closing aofile. But already closed");
		return;
	}

	aofile_inserted.v=0;

	if (aofile_type==AOFILE_TYPE_RAW) {
		debug_printf (VERBOSE_INFO,"Closing aofile type RAW");
		fclose(ptr_aofile);
	}

#ifdef USE_SNDFILE

	if (aofile_type==AOFILE_TYPE_WAV) {
		debug_printf (VERBOSE_INFO,"Closing aofile type WAV");
		sf_close(output_wavfile);
	}

#endif


}


void aofile_send_frame(char *buffer)
{
	int escritos;


	//printf ("buffer: %p ptr_aofile: %p\n",buffer,ptr_aofile);

	//copiamos a buffer temporal pasandolo a unsigned
	//Esto conviene por:
	//aofile a wav, solo deja generar archivos de 8 bit unsigned
	//memcpy(aofile_buffer,buffer,AUDIO_BUFFER_SIZE);


        //Convertimos buffer signed en unsigned
        char *aofile_buffer_orig;
        aofile_buffer_orig=aofile_buffer;
        unsigned char valor_unsigned;

        int i;
        for (i=0;i<AUDIO_BUFFER_SIZE*2;i++) { //*2 porque es stereo

		//Pero si genera rwa, el archivo de salida es mono
		//sumar los dos canales en 1
		if (aofile_type==AOFILE_TYPE_RAW) {
			int canal_izq;
			int canal_der;
			canal_izq=*buffer;
			buffer++;
			canal_der=*buffer;

			int suma=(canal_izq+canal_der)/2;
			char suma_byte=suma; //necesario???

			valor_unsigned=suma_byte;
		}

		else {
	                valor_unsigned=*buffer;
		}
        	valor_unsigned=128+valor_unsigned;

               	*aofile_buffer=valor_unsigned;

                buffer++;
		aofile_buffer++;

        }


	aofile_buffer=aofile_buffer_orig;

	//Envio de audio a raw file
	if (aofile_type==AOFILE_TYPE_RAW) {

		//escritos=fwrite(aofile_buffer, 1, AUDIO_BUFFER_SIZE*2, ptr_aofile);  //*2 porque es stereo
		escritos=fwrite(aofile_buffer, 1, AUDIO_BUFFER_SIZE, ptr_aofile);  //es mono el rwa

		//if (escritos!=AUDIO_BUFFER_SIZE*2) {
		if (escritos!=AUDIO_BUFFER_SIZE) {
                	        debug_printf(VERBOSE_ERR,"Unable to write to aofile %s",aofilename);
	                        aofilename=NULL;
        	                aofile_inserted.v=0;


			//debug_printf(VERBOSE_ERR,"Bytes escritos: %d\n",escritos);
		}
	}

#ifdef USE_SNDFILE
	//Envio de audio a wav file
	if (aofile_type==AOFILE_TYPE_WAV) {
		aofile_send_frame_wav(aofile_buffer);
	}
#endif

}

void set_active_audio_buffer(void)
{
        if (audio_buffer_switch.v==0) {
                audio_buffer=audio_buffer_one;
		audio_buffer_playback=audio_buffer_two;
        }
        else {
                audio_buffer=audio_buffer_two;
		audio_buffer_playback=audio_buffer_one;
        }


}

void audio_empty_buffer(void)
{

	if (audio_buffer==NULL) return;

	debug_printf (VERBOSE_DEBUG,"Emptying audio buffer");

	int i=0;
	while (i<AUDIO_BUFFER_SIZE*2) { //*2 porque es stereo
		audio_buffer[i++]=0;
	}

}

int si_audio_silenced(void)
{
	if (silence_detection_counter==SILENCE_DETECTION_MAX) return 1;
	else return 0;
}

void reset_silence_detection_counter(void)
{
    silence_detection_counter=0;
}

void reset_beeper_silence_detection_counter(void)
{
    beeper_silence_detection_counter=0;
    reset_silence_detection_counter();
}


//Enviar el buffer de sonido actual al driver y conmutar al otro.
//Se llama cada FRAMES_VECES_BUFFER_AUDIO frames desde envio_audio,
//pero tambien en cuanto el buffer se llena (ver
//audio_send_stereo_sample): si el envio por temporizador se retrasa
//(rafaga de recuperacion tras una pausa del host, comandos ZRCP,
//etc.) la CPU sigue generando muestras y antes se sobrescribia la
//ultima posicion, perdiendo un buffer entero de 100 ms de la senal
//MIC sin dejar rastro. En hardware real el conector MIC no pierde
//trozos de la forma de onda, asi que el buffer lleno se envia ya.
void audio_flush_playback_buffer(void)
{
        if (audio_buffer==NULL) return;

        contador_frames_veces_buffer_audio=0;

		//Si el buffer no esta lleno, rellenar el resto con el
		//ultimo nivel (como haria el nodo analogico al quedarse
		//sin muestras): enviarlo tal cual repetia audio antiguo
		//del buffer, duplicando trozos de la forma de onda
		if (audio_buffer_indice<AUDIO_BUFFER_SIZE*2-2 && audio_buffer_indice>=2) {
			char valor_izquierdo=audio_buffer[audio_buffer_indice-2];
			char valor_derecho=audio_buffer[audio_buffer_indice-1];
			while (audio_buffer_indice<AUDIO_BUFFER_SIZE*2-2) {
				audio_buffer[audio_buffer_indice++]=valor_izquierdo;
				audio_buffer[audio_buffer_indice++]=valor_derecho;
			}
		}

        zeng_online_client_end_audio_frame_stuff();

		audio_buffer_switch.v ^=1;
		audio_buffer_indice=0;
		set_active_audio_buffer();

		if (aofile_inserted.v) {
			aofile_send_frame(audio_buffer_playback);
		}

		if (silence_detection_counter!=SILENCE_DETECTION_MAX) {
			audio_send_frame(audio_buffer_playback);
		}
}

void envio_audio(void)
{


	//Si aofile, silencio=0
	if (aofile_inserted.v) reset_silence_detection_counter();

    //Si esta el menu abierto pero la emulacion en menu esta pausada, volver
    //Nota: en el caso que no haya multitask, a esta funcion ya no se llama nunca
    //aqui se llama desde timer_check_interrupt(), este se llama en emulacion con menu cerrado,
    //con menu abierto y setting de emulacion en menu pausada,
    //pero con menu abierto y setting de multitask off, no se llama nunca
    if (menu_abierto && menu_emulation_paused_on_menu) return;


	//Incrementar si conviene y avisar con mensaje por debug cuando se llega al maximo
	if (beeper_silence_detection_counter!=SILENCE_DETECTION_MAX) {
		beeper_silence_detection_counter++;
		if (beeper_silence_detection_counter==SILENCE_DETECTION_MAX) debug_printf(VERBOSE_DEBUG,"Beeper Silence detected");
	}

    //printf("silence_detection_counter: %d\n",silence_detection_counter);
	//Incrementar si conviene y avisar con mensaje por debug cuando se llega al maximo
	if (silence_detection_counter!=SILENCE_DETECTION_MAX) {
		silence_detection_counter++;
		if (audio_using_sdl2) reset_silence_detection_counter(); //workaround para que no salte detector con sdl2

		if (silence_detector_setting.v==0) reset_silence_detection_counter();

		if (silence_detection_counter==SILENCE_DETECTION_MAX) debug_printf(VERBOSE_DEBUG,"Silence detected");
	}

	//para aumentar buffer sonido
	contador_frames_veces_buffer_audio++;

    int frames_por_buffer_audio=FRAMES_VECES_BUFFER_AUDIO;

    if (machine_60hz.v) {
        frames_por_buffer_audio=6;
    }

	if (contador_frames_veces_buffer_audio>=frames_por_buffer_audio) {
		contador_frames_veces_buffer_audio=0;
		//El buffer se envia al llenarse (audio_send_stereo_
		//sample), no por temporizador: enviarlo por
		//temporizador rellenando con el ultimo nivel estiraba
		//un pulso o un hueco 20 ms cada dos buffers, y enviar
		//el resto antiguo duplicaba audio. Solo se envia un
		//buffer parcial si la generacion de muestras se ha
		//detenido (pausa, menu), para no dejarlo retenido
		static int indice_anterior=-1;
		static int envios_sin_muestras_nuevas=0;
		if (audio_buffer_indice>0 && audio_buffer_indice==indice_anterior) {
			envios_sin_muestras_nuevas++;
			if (envios_sin_muestras_nuevas>=2) {
				audio_flush_playback_buffer();
				envios_sin_muestras_nuevas=0;
			}
		}
		else {
			envios_sin_muestras_nuevas=0;
		}
		indice_anterior=audio_buffer_indice;
        }

	mid_frame_event();

	midi_output_frame_event();

}


void set_value_beeper_on_array(char value)
{
        if (beeper_silence_detection_counter==SILENCE_DETECTION_MAX) {
            //printf("no escribir en buffer beeper\n");
            return;
        }

                if (beeper_real_enabled) {
                        int i;
                        i=t_estados % screen_testados_linea;
                        if (i>=0 && i<CURRENT_BEEPER_ARRAY_LENGTH) {
                                buffer_beeper[i]=value;
                        }
                }
}

char beeper_get_last_value_send(void)
{
                if (MACHINE_IS_SPECTRUM) {
                        return value_beeper;
                }

                else if (MACHINE_IS_ZX8081) {
                        return da_amplitud_speaker_zx8081();
                }

                else if (MACHINE_IS_MSX) {
                        return da_amplitud_speaker_msx();
                }

                else if (MACHINE_IS_SVI) {
                        return da_amplitud_speaker_svi();
                }

		else if (MACHINE_IS_ACE) {
			return da_amplitud_speaker_ace();
		}

		//Sera Z88
                //else if (MACHINE_IS_Z88) {
                return z88_get_beeper_sound();
                //}
}

void beeper_new_line(void) {

        if (beeper_silence_detection_counter==SILENCE_DETECTION_MAX) return;


                int i;

                //en principio inicializamos el primer valor con el ultimo out del border
		buffer_beeper[0]=beeper_get_last_value_send();

                //Siguientes valores inicializamos a 65535
                for (i=1;i<CURRENT_BEEPER_ARRAY_LENGTH;i++) buffer_beeper[i]=65535;

		//printf ("beeper array length: %d\n",i);
}

char get_value_beeper_sum_array(void)
{
        if (beeper_silence_detection_counter==SILENCE_DETECTION_MAX) {
		//Si estamos en beeper silencio, retornamos siempre ultimo valor enviado
		return beeper_get_last_value_send();
	}

        char result_8bit;
        char leido8bit;

        int result;

        //Primer valor
        leido8bit=buffer_beeper[0];
        result=leido8bit;

        int i;
        for (i=0;i<screen_testados_linea;i++) {
                if (buffer_beeper[i]!=65535) leido8bit=buffer_beeper[i];

                //vamos sumando valores
                result +=leido8bit;
        }

        //Finalmente dividimos entre total
        result =  result / screen_testados_linea;

        //este valor debe entrar en el rango de char
        if (result>127 || result<-128) debug_printf (VERBOSE_DEBUG,"Beeper audio value out of range: %d",result);
        //printf ("result: %d\n",result);

        result_8bit=result;

        return result_8bit;
}



//Esto deberia ser char, pero pongo int para ver si asi el sonido en raspberry, bajando el volumen, va bien, pero ni asi
//TODO
int audio_adjust_volume(int valor_enviar)
{
                                int v;

				v=valor_enviar;

                                v=v*audiovolume;

				v=v/100;

                                return v;
}

#define FREQ_PLUS 12800
int grados_nagra=0;
void audio_apply_nagra_effect(void)
{

    int valor_sin=util_get_cosine(grados_nagra);

    int izq=audio_valor_enviar_sonido_izquierdo;
    int der=audio_valor_enviar_sonido_derecho;

    izq=(izq*valor_sin)/10000;
    der=(der*valor_sin)/10000;

    audio_valor_enviar_sonido_izquierdo=izq;
    audio_valor_enviar_sonido_derecho=der;

}

void audio_apply_nagra_effect_mono(void)
{

    int valor_sin=util_get_cosine(grados_nagra);

    audio_valor_enviar_sonido=(audio_valor_enviar_sonido*valor_sin)/10000;

}




void audio_apply_nagra_effect_beeper(void)
{

    int valor_sin=util_get_cosine(grados_nagra);

    int izq=value_beeper;

    izq=(izq*valor_sin)/10000;

    value_beeper=izq;


}

void audio_apply_nagra_effect_next(void)
{
    int inc=(360*FREQ_PLUS)/FRECUENCIA_SONIDO;

    grados_nagra +=inc;
}



/* Frecuencias notas musicales, incluido longitud de onda
extraido de http://www.phy.mtu.edu/~suits/notefreqs.html
y
http://liutaiomottola.com/formulae/freqtab.htm

Note	Frequency (Hz)	Wavelength (cm)
C0	16.35 	2109.89
C#0  	17.32 	1991.47
D0	18.35 	1879.69
D#0  	19.45 	1774.20
E0	20.60 	1674.62
F0	21.83 	1580.63
F#0  	23.12 	1491.91
G0	24.50 	1408.18
G#0  	25.96 	1329.14
A0	27.50 	1254.55
A#0  	29.14 	1184.13
B0	30.87 	1117.67
C1	32.70 	1054.94
C#1  	34.65 	995.73
D1	36.71 	939.85
D#1  	38.89 	887.10
E1	41.20 	837.31
F1	43.65 	790.31
F#1  	46.25 	745.96
G1	49.00 	704.09
G#1  	51.91 	664.57
A1	55.00 	627.27
A#1  	58.27 	592.07
B1	61.74 	558.84
C2	65.41 	527.47
C#2  	69.30 	497.87
D2	73.42 	469.92
D#2  	77.78 	443.55
E2	82.41 	418.65
F2	87.31 	395.16
F#2  	92.50 	372.98
G2	98.00 	352.04
G#2  	103.83 	332.29
A2	110.00 	313.64
A#2  	116.54 	296.03
B2	123.47 	279.42
C3	130.81 	263.74
C#3  	138.59 	248.93
D3	146.83 	234.96
D#3  	155.56 	221.77
E3	164.81 	209.33
F3	174.61 	197.58
F#3  	185.00 	186.49
G3	196.00 	176.02
G#3  	207.65 	166.14
A3	220.00 	156.82
A#3  	233.08 	148.02
B3	246.94 	139.71
C4	261.63 	131.87
C#4  	277.18 	124.47
D4	293.66 	117.48
D#4  	311.13 	110.89
E4	329.63 	104.66
F4	349.23 	98.79
F#4  	369.99 	93.24
G4	392.00 	88.01
G#4  	415.30 	83.07
A4	440.00 	78.41
A#4  	466.16 	74.01
B4	493.88 	69.85
C5	523.25 	65.93
C#5  	554.37 	62.23
D5	587.33 	58.74
D#5  	622.25 	55.44
E5	659.25 	52.33
F5	698.46 	49.39
F#5  	739.99 	46.62
G5	783.99 	44.01
G#5  	830.61 	41.54
A5	880.00 	39.20
A#5  	932.33 	37.00
B5	987.77 	34.93
C6	1046.50 	32.97
C#6  	1108.73 	31.12
D6	1174.66 	29.37
D#6  	1244.51 	27.72
E6	1318.51 	26.17
F6	1396.91 	24.70
F#6  	1479.98 	23.31
G6	1567.98 	22.00
G#6  	1661.22 	20.77
A6	1760.00 	19.60
A#6  	1864.66 	18.50
B6	1975.53 	17.46
C7	2093.00 	16.48
C#7  	2217.46 	15.56
D7	2349.32 	14.69
D#7  	2489.02 	13.86
E7	2637.02 	13.08
F7	2793.83 	12.35
F#7  	2959.96 	11.66
G7	3135.96 	11.00
G#7  	3322.44 	10.38
A7	3520.00 	9.80
A#7  	3729.31 	9.25
B7	3951.07 	8.73
C8	4186.01 	8.24
C#8  	4434.92 	7.78
D8	4698.63 	7.34
D#8  	4978.03 	6.93
E8	5274.04 	6.54
F8	5587.65 	6.17
F#8  	5919.91 	5.83
G8	6271.93 	5.50
G#8  	6644.88 	5.19
A8	7040.00 	4.90
A#8  	7458.62 	4.63
B8	7902.13 	4.37
C9 	8372.018 	4.1
C#9 	8869.844 	3.8
D9	9397.272 	3.6
D#9 	9956.064 	3.4
E9 	10548.084 	3.2
F9 	11175.304 	3
F#9 	11839.82 	2.9
G9 	12543.856 	2.7
G#9 	13289.752 	2.6
A9	14080 	2.4
A#9 	14917.24 	2.3
B9 	15804.264 	2.2


*/

//10 octavas. 12 notas por cada octava
//#define NOTAS_MUSICALES_OCTAVAS 10
//#define NOTAS_MUSICALES_NOTAS_POR_OCTAVA 12
//sacamos la lista con: cat audio.c|sed 's/\..*//'|awk '{printf "\{\"%s\",%s\},\n",$1,$2}'

#define MID_FORMAT_INITIAL_NOTE_OFFSET 12

nota_musical tabla_notas_musicales[MAX_NOTAS_MUSICALES]={
{"C0",16},       //valor 12 en codificacion midi
{"C#0",17},
{"D0",18},
{"D#0",19},
{"E0",20},
{"F0",21},
{"F#0",23},
{"G0",24},
{"G#0",25},   //20 en codificacion midi
{"A0",27},
{"A#0",29},
{"B0",30},
{"C1",32},
{"C#1",34},
{"D1",36},
{"D#1",38},
{"E1",41},
{"F1",43},
{"F#1",46},  //30 en codificacion midi
{"G1",49},
{"G#1",51},
{"A1",55},
{"A#1",58},
{"B1",61},
{"C2",65},
{"C#2",69},
{"D2",73},
{"D#2",77},
{"E2",82},  //40 en codificacion midi
{"F2",87},
{"F#2",92},
{"G2",98},
{"G#2",103},
{"A2",110},
{"A#2",116},
{"B2",123},
{"C3",130},
{"C#3",138},
{"D3",146}, //50 en codificacion midi
{"D#3",155},
{"E3",164},
{"F3",174},
{"F#3",185},
{"G3",196},
{"G#3",207},
{"A3",220},
{"A#3",233},
{"B3",246},
{"C4",261}, //60 en codificacion midi
{"C#4",277},
{"D4",293},
{"D#4",311},
{"E4",329},
{"F4",349},
{"F#4",369},
{"G4",392},
{"G#4",415},
{"A4",440},
{"A#4",466}, //70 en codificacion midi
{"B4",493},
{"C5",523},
{"C#5",554},
{"D5",587},
{"D#5",622},
{"E5",659},
{"F5",698},
{"F#5",739},
{"G5",783},
{"G#5",830}, //80 en codificacion midi
{"A5",880},
{"A#5",932},
{"B5",987},
{"C6",1046},
{"C#6",1108},
{"D6",1174},
{"D#6",1244},
{"E6",1318},
{"F6",1396},
{"F#6",1479}, //90 en codificacion midi
{"G6",1567},
{"G#6",1661},
{"A6",1760},
{"A#6",1864},
{"B6",1975},
{"C7",2093},
{"C#7",2217},
{"D7",2349},
{"D#7",2489},
{"E7",2637}, //100 en codificacion midi
{"F7",2793},
{"F#7",2959},
{"G7",3135},
{"G#7",3322},
{"A7",3520},
{"A#7",3729},
{"B7",3951},
{"C8",4186},
{"C#8",4434},
{"D8",4698}, //110 en codificacion midi
{"D#8",4978},
{"E8",5274},
{"F8",5587},
{"F#8",5919},
{"G8",6271},
{"G#8",6644},
{"A8",7040},
{"A#8",7458},
{"B8",7902},
{"C9",8372}, //120 en codificacion midi
{"C#9",8869},
{"D9",9397},
{"D#9",9956},
{"E9",10548},
{"F9",11175},
{"F#9",11839},
{"G9",12543}, //127 en codificacion midi
{"G#9",13289}, //a partir de 128 no tiene sentido en estandar midi
{"A9",14080},
{"A#9",14917},
{"B9",15804}
};




//Para si hay que retornar una nota desconocida;
char *unknown_nota_musical="XX";

//convertir nombre nota en formato string a formato mid
//Si no coincide, retornar -1
int get_mid_number_note(char *str)
{
    //TODO: en teoria valores de notas midi mayores de 127 no existen, por tanto G#9, A9, A#9 y B9 no existen en midi
    //Por tanto esta funcion deberia evitar esas notas finales no válidas

	//nota_musical tabla_notas_musicales[MAX_NOTAS_MUSICALES]={
	const int offset_inicial=MID_FORMAT_INITIAL_NOTE_OFFSET;  //C0=12

	//cadena vacia, -1
	if (str[0]==0) return -1;

	int i;
	for (i=0;i<MAX_NOTAS_MUSICALES;i++) {
		if (!strcasecmp(str,tabla_notas_musicales[i].nombre)) return i+offset_inicial;
	}

	return -1;
}


//devuelve nombre nota, segun su valor de nota midi
char *get_note_name_by_mid_number(int index)
{
	if (index<MID_FORMAT_INITIAL_NOTE_OFFSET || index>=MID_FORMAT_INITIAL_NOTE_OFFSET+MAX_NOTAS_MUSICALES) return unknown_nota_musical;

	else return tabla_notas_musicales[index-MID_FORMAT_INITIAL_NOTE_OFFSET].nombre;
}


//convertir nombre nota en formato string a frecuencia
//Si no coincide, retornar -1
int get_frequency_note(char *str)
{

	//cadena vacia, -1
	if (str[0]==0) return -1;

	int i;
	for (i=0;i<MAX_NOTAS_MUSICALES;i++) {
		if (!strcasecmp(str,tabla_notas_musicales[i].nombre)) return tabla_notas_musicales[i].frecuencia;
	}

	return -1;
}

//devuelve nombre nota, segun su frecuencia se aproxime lo maximo
char *get_note_name(int frecuencia)
{
//nota_musical tabla_notas_musicales[MAX_NOTAS_MUSICALES]

	int i;

	int diferencia_anterior=99999999;

	int diferencia;

	for (i=0;i<MAX_NOTAS_MUSICALES;i++) {
		diferencia=frecuencia-tabla_notas_musicales[i].frecuencia;
		//nos interesa el valor absoluto
		if (diferencia<0) diferencia=-diferencia;

		//si es menor que anterior, guardamos y seguimos
		if (diferencia<diferencia_anterior) diferencia_anterior=diferencia;
		else {
			//si es mayor, fin bucle
			break;
		}
	}

	//retornamos indice anterior. tambien tener en cuenta que si se llega al final del array, i=MAX_NOTAS_MUSICALES, pero al restar 1,
	//nos situaremos en el ultimo item
	int indice_result=i-1;
	if (i<0) i=0;

	//debug_printf (VERBOSE_DEBUG,"Nota frecuencia: %d Indice result: %d nota: %s",frecuencia,indice_result,tabla_notas_musicales[indice_result].nombre);
	return tabla_notas_musicales[indice_result].nombre;
}


//devuelve nombre nota, segun su indice (igual que el pitch)
char *get_note_name_by_index(int index)
{
	if (index<0 || index>=MAX_NOTAS_MUSICALES) return unknown_nota_musical;

	else return tabla_notas_musicales[index].nombre;
}


//devuelve frecuencia nota, segun su indice
int get_note_frequency_by_index(int index)
{
	if (index<0 || index>=MAX_NOTAS_MUSICALES) return 1; //1-> frecuencia desconocida, para no retornar 0 y provocar posibles divisiones por 0

	else return tabla_notas_musicales[index].frecuencia;
}

//devuelve numero nota (0...6 do,re... si), si es sostenido, y numero de octava, segun string obtenido de funcion get_note_name
//Devuelve nota -1 si string no coincide con lo esperado
void get_note_values(char *texto,int *nota_final,int *si_sostenido,int *octava)
{
	char *nota_string="cdefgab";

	int i;

	*nota_final=-1;
	*octava=0;
	for (i=0;i<7;i++) {
		if (letra_minuscula(texto[0])==nota_string[i]) {
			*nota_final=i;
			break;
		}
	}

	*si_sostenido=0;
	if (*nota_final>=0) {
		if (texto[1]=='#') {
			*si_sostenido=1;
			*octava=texto[2]-'0';
		}
		else {
			*octava=texto[1]-'0';
		}
	}
}

int set_audiodriver_null(void) {
                        audio_init=audionull_init;
                        audio_send_frame=audionull_send_frame;
                        audio_thread_finish=audionull_thread_finish;
                        audio_end=audionull_end;
			audio_get_buffer_info=audionull_get_buffer_info;
                        audio_can_record_input=audionull_can_record_input;
                        return 0;

                }


//Ha fallado el init del driver de audio y hacemos fallback a null
void fallback_audio_null(void)
{
	//debug_printf (VERBOSE_ERR,"Error using audio output driver %s. Fallback to null",audio_new_driver_name);
    debug_printf (VERBOSE_ERR,"Error using audio output driver. Fallback to null");
	set_audiodriver_null();
	audio_init();
}


/*

temporal escribir frecuencia en archivo
Se puede llamar aqui desde envio_audio, para generar un archivo de log de frecuencias de sonido cada 1/10 segundos
la manera de llamar seria:
                //temp
                int freq=temp_audio_return_frecuencia_buffer();
                printf ("freq: %d\n",freq);
                temp_write_frequency_disk(freq);

esto justo antes de

             //conmutar audio buffer
                audio_buffer_switch.v ^=1;

Se utiliza luego el programa freqlog_to_rwa.c para pasar ese archivo de log de frecuencias a un archivo de audio

La funcion siguiente temp_audio_return_frecuencia_buffer tambien es en pruebas

*/
void temp_write_frequency_disk(int f)
{
	unsigned char buffer[2];

	buffer[0]=f&0xFF;
	buffer[1]=(f>>8)&0xFF;

	FILE *ptr_file;


	ptr_file=fopen("pruebafreq.log","a");
                                  if (!ptr_file)
                                {
                                      debug_printf (VERBOSE_ERR,"Unable to open Freq file");
                                  }

				else {
                                        fwrite(buffer, 1, 2, ptr_file);

                                  fclose(ptr_file);

				}

}



//casi misma funcion que saca la frecuencia del buffer de sonido usado en view waveform
int temp_audio_return_frecuencia_buffer(void)
{


	//Obtenemos tambien cuantas veces cambia de signo (y por tanto, obtendremos frecuencia aproximada)
        int cambiossigno=0;
        int signoanterior=0;
        int signoactual=0;

        char valor_sonido;


        z80_byte valor_sonido_sin_signo;
        z80_byte valor_anterior_sin_signo=0;

        int i;
        for (i=0;i<AUDIO_BUFFER_SIZE;i++) {
                valor_sonido=audio_buffer[i];

                valor_sonido_sin_signo=valor_sonido;

                if (valor_sonido_sin_signo>valor_anterior_sin_signo) signoactual=+1;
                if (valor_sonido_sin_signo<valor_anterior_sin_signo) signoactual=-1;

                valor_anterior_sin_signo=valor_sonido_sin_signo;

                if (signoactual!=signoanterior) {
                        cambiossigno++;
                        signoanterior=signoactual;
                }

        }

        //Calculo frecuencia aproximada
        return ((FRECUENCIA_SONIDO/AUDIO_BUFFER_SIZE)*cambiossigno)/2;


}




//Mezclar la salida actual de sonido con el audiodac.
//El audiodac es muy simple, lo que hace es generar un valor de onda de 8 bits signed
void audiodac_mix(void)
{
	//Pasar valor a signed
	char valor_signed_audiodac=(audiodac_last_value_data-128);


    if (audio_nagra_effect.v) {
        int valor_sin=util_get_cosine(grados_nagra);

        valor_signed_audiodac=(valor_signed_audiodac*valor_sin)/10000;
    }

	//Mezclar con el valor de salida
	int v;
	v=audio_valor_enviar_sonido_izquierdo+valor_signed_audiodac;
	v /=2;
	audio_valor_enviar_sonido_izquierdo=v;

	v=audio_valor_enviar_sonido_derecho+valor_signed_audiodac;
	v /=2;
	audio_valor_enviar_sonido_derecho=v;

}




//Obtener valores medio, maximo, minimo etc del buffer de audio de salida
void audio_get_audiobuffer_stats(audiobuffer_stats *audiostats)
{
        //Obtenemos antes valor medio total y tambien maximo y minimo
        //Esto solo es necesario para dibujar onda llena

        //Obtenemos tambien cuantas veces cambia de signo (y por tanto, obtendremos frecuencia aproximada)

/*
Obtener:
valor maximo
valor minimo
valor medio
frecuencia aproximada
volumen maximo


struct s_audiobuffer_stats
{
        int maximo;
        int minimo;
        int medio;
        int frecuencia;
        int volumen;
};

typedef struct s_audiobuffer_stats audiobuffer_stats;

*/
        int cambiossigno=0;
        int signoanterior=0;
        int signoactual=0;

        int audiomedio=0,audiomin=127,audiomax=-128;

        char valor_sonido;

		int valor_sonido_mezcla_stereo;


        z80_byte valor_sonido_sin_signo;
        z80_byte valor_anterior_sin_signo=0;

        //En AY Player tambien se usa una funcion similar. Se deberia estandarizar
        int i;
        for (i=0;i<AUDIO_BUFFER_SIZE;i++) {

				//if (audio_driver_accepts_stereo.v) {
					valor_sonido_mezcla_stereo=(audio_buffer[i*2]+audio_buffer[(i*2)+1])/2;
					valor_sonido=valor_sonido_mezcla_stereo;
				//}

				//else valor_sonido=audio_buffer[i];

                audiomedio +=valor_sonido;

                if (valor_sonido>audiomax) audiomax=valor_sonido;
                if (valor_sonido<audiomin) audiomin=valor_sonido;

                valor_sonido_sin_signo=128+valor_sonido;
				//if (valor_sonido<0) printf ("%d %d\n",valor_sonido,valor_sonido_sin_signo);

                if (valor_sonido_sin_signo>valor_anterior_sin_signo) signoactual=+1;
                if (valor_sonido_sin_signo<valor_anterior_sin_signo) signoactual=-1;

                valor_anterior_sin_signo=valor_sonido_sin_signo;

                if (signoactual!=signoanterior) {
                        cambiossigno++;
                        signoanterior=signoactual;
                }

        }

       //Calculo frecuencia aproximada
        //menu_audio_draw_sound_wave_frecuencia_aproximada=((FRECUENCIA_SONIDO/AUDIO_BUFFER_SIZE)*cambiossigno)/2;
        int frecuencia=((FRECUENCIA_SONIDO/AUDIO_BUFFER_SIZE)*cambiossigno)/2;

        //printf ("%d %d %d %d\n",FRECUENCIA_SONIDO,AUDIO_BUFFER_SIZE,cambiossigno,menu_audio_draw_sound_wave_frecuencia_aproximada);


        audiomedio /=AUDIO_BUFFER_SIZE;




	audiostats->maximo=audiomax;
	audiostats->minimo=audiomin;
	audiostats->medio=audiomedio;
	audiostats->frecuencia=frecuencia;

	//Falta obtener volumen




	//Sacamos volumen como el mayor valor de los dos, maximo o minimo
        //Obtenemos valores absolutos
        audiomax=util_get_absolute(audiomax);
        audiomin=util_get_absolute(audiomin);

        //Nos quedamos con el valor mayor
        int volumen=audiomax; //Suponemos este pero no tiene por que ser asi

        if (audiomin>audiomax) volumen=audiomin;

        //Ahora tenemos valor entre 0 y 128.

	//Le restamos el valor medio (en valor absoluto), para "centrar" el valor en la linea del 0
	volumen -=util_get_absolute(audiomedio);

	//Por si acaso, aunque no deberia pasar
	if (volumen<0) volumen=0;
	if (volumen>127) volumen=127;

	audiostats->volumen=volumen;





        int volumen_escalado=volumen;

        //Ahora tenemos valor entre 0 y 128. Pasar a entre 0 y 15
        //int valor_escalado=(mayor*16)/128;
        volumen_escalado=(volumen_escalado*16)/128;

        //Vigilar que no pase de 15
        if (volumen_escalado>15) volumen_escalado=15;

	audiostats->volumen_escalado=volumen_escalado;



}

char audio_change_top_speed_sound(char sonido)
{
	int valor_sonido=sonido;

        //
        //Valor random
        ay_randomize(0);

        //randomize_noise es valor de 16 bits
        int aleatorio=randomize_noise[0] % 100;
        valor_sonido=valor_sonido*aleatorio;
        valor_sonido=valor_sonido/100;


        //printf ("sonido: %d valor_sonido: %d dividir: %d\n",sonido,valor_sonido,dividir);

        sonido=valor_sonido;

	return sonido;
}


int audio_change_top_speed_index=0;
//Esta no la utilizo, era un intento de distorsionar el sonido de carga mediante onda senoidal

char old_audio_change_top_speed_sound(char sonido)
{
	int valor_sonido=sonido;
	char dividir=audio_sine_table[audio_change_top_speed_index];



	/*
	//
	//Dividir

	//Evitar division por 0

	if (dividir==0) {
		int signo=util_get_sign(valor_sonido);
		valor_sonido=127;
		valor_sonido=valor_sonido * signo;
	}
	else {
		valor_sonido=valor_sonido*100;
		valor_sonido=valor_sonido/dividir;

		if (valor_sonido>127) valor_sonido=127;
		if (valor_sonido<-127) valor_sonido=-127;

		printf ("indice: %d sonido: %d valor_sonido: %d dividir: %d\n",audio_change_top_speed_index,sonido,valor_sonido,dividir);
	}

	*/





	//
	// Multiplicar
	valor_sonido=valor_sonido*dividir;
	valor_sonido=valor_sonido/100;

	//Y bajamos un poco el volumen para que no sea tan molesto
	valor_sonido /=2;



	/*
	//
	// Mezclar
	valor_sonido=valor_sonido+dividir;
	valor_sonido /=2;
	*/



	//printf ("sonido: %d valor_sonido: %d dividir: %d\n",sonido,valor_sonido,dividir);

	sonido=valor_sonido;



	//Mover el indice el incremento correspondiente
	audio_change_top_speed_index+=(FRECUENCIA_CONSTANTE_NORMAL_SONIDO-FREQ_TOP_SPEED_CHANGE);

	if (audio_change_top_speed_index>=FREQ_TOP_SPEED_CHANGE) audio_change_top_speed_index -=FREQ_TOP_SPEED_CHANGE;

	return sonido;
}

//Ultimos valores recibidos a los dos canales antes de pasar por el resample a 1 bit
char left_channel_before_1bit_process=0;
char right_channel_before_1bit_process=0;

//Ultimos valores enviados a los dos canales despues de pasar por el resample de 1 bit
char left_channel_after_1bit_process=0;
char right_channel_after_1bit_process=0;

void audio_function_resample_1bit(char *p_valor_sonido_izquierdo,char *p_valor_sonido_derecho)
{

	char valor_sonido_izquierdo,valor_sonido_derecho;

	//printf ("comparar0 %d %d\n",*p_valor_sonido_izquierdo,left_channel_before_1bit_process);

	valor_sonido_izquierdo=*p_valor_sonido_izquierdo;
	valor_sonido_derecho=*p_valor_sonido_derecho;



	int volumen_resample=64;



	char inicial_valor_sonido_izquierdo,inicial_valor_sonido_derecho;

	inicial_valor_sonido_izquierdo=valor_sonido_izquierdo;
	inicial_valor_sonido_derecho=valor_sonido_derecho;

	//printf ("comparar %d %d\n",valor_sonido_izquierdo,left_channel_before_1bit_process);



	//Si la onda "sube", es +1
	if (valor_sonido_izquierdo>left_channel_before_1bit_process) {
		//printf ("superior\n");
		valor_sonido_izquierdo=+volumen_resample;
	}
	//Si la onda "baja", es -1
	else if (valor_sonido_izquierdo<left_channel_before_1bit_process) {
		valor_sonido_izquierdo=-volumen_resample;
		//printf("inferior\n");
	}
	//Si la onda esta igual, damos valor anterior
	else {
		//printf("igual\n");
		valor_sonido_izquierdo=left_channel_after_1bit_process;
	}


	//Lo mismo para el canal derecho
	if (valor_sonido_derecho>right_channel_before_1bit_process) valor_sonido_derecho=+volumen_resample;
	else if (valor_sonido_derecho<right_channel_before_1bit_process) valor_sonido_derecho=-volumen_resample;
	else valor_sonido_derecho=right_channel_after_1bit_process;


	//Guardamos valores pre-procesado
	left_channel_before_1bit_process=inicial_valor_sonido_izquierdo;
	right_channel_before_1bit_process=inicial_valor_sonido_derecho;

	//Guardamos valores post-procesado
	left_channel_after_1bit_process=valor_sonido_izquierdo;
	right_channel_after_1bit_process=valor_sonido_derecho;


	//Guardamos los resultados en los punteros
	*p_valor_sonido_izquierdo=valor_sonido_izquierdo;
	*p_valor_sonido_derecho=valor_sonido_derecho;

}

//Generador de tonos para el menu
z80_bit audio_menu_tone_generator_active={0};
int audio_menu_tone_generator_frequency=0;
int audio_menu_tone_generator_last_output=0; //0 o 1
int audio_menu_tone_generator_contador_frecuencia=0;
int audio_menu_tone_generator_volume=20;
int audio_menu_tone_generator_duration=0; //En segundos*FRECUENCIA_CONSTANTE_NORMAL_SONIDO

//Reproducir una frecuencia
//Duracion en frames de video
void audio_menu_tone_generator_play_freq(int frecuencia,int duracion)
{
    //Si está reproduciendose ya uno, no lanzar otro, tiene preferencia el que ya esta sonando
    if (audio_menu_tone_generator_active.v) return;

    audio_menu_tone_generator_frequency=frecuencia;
    audio_menu_tone_generator_contador_frecuencia=0;
    audio_menu_tone_generator_last_output=0;
    audio_menu_tone_generator_duration=duracion*312;

    audio_menu_tone_generator_active.v=1;

}

//Reproducir una nota
//Duracion en frames de video
void audio_menu_tone_generator_play_note(char *nota,int duracion)
{
    //printf("Play %s\n",nota);

    int frecuencia=get_frequency_note(nota);
    if (nota>=0) audio_menu_tone_generator_play_freq(frecuencia,duracion);
}


//Detener sonido en curso
void audio_menu_tone_generator_stop(void)
{
    audio_menu_tone_generator_active.v=0;
}

//Llamar aqui cada 15600 Hz (al final de cada scanline)
void audio_menu_tone_generator_timer_event(void)
{
    audio_menu_tone_generator_contador_frecuencia +=audio_menu_tone_generator_frequency;

    if (audio_menu_tone_generator_contador_frecuencia >= FRECUENCIA_CONSTANTE_NORMAL_SONIDO / 2) {
        audio_menu_tone_generator_contador_frecuencia -=FRECUENCIA_CONSTANTE_NORMAL_SONIDO / 2;
        audio_menu_tone_generator_last_output ^=1;
    }
    //printf("%d\n",audio_menu_tone_generator_duration);

    audio_menu_tone_generator_duration--;
    if (audio_menu_tone_generator_duration<=0) {
        audio_menu_tone_generator_active.v=0;
    }
}

void audio_menu_tone_generator_get_output(char *valor_sonido_izquierdo,char *valor_sonido_derecho)
{
    //Primero hacer las sumas con valores enteros
    int izquierdo=*valor_sonido_izquierdo;
    int derecho=*valor_sonido_derecho;

    if (audio_menu_tone_generator_last_output) {
        izquierdo +=audio_menu_tone_generator_volume;
        derecho +=audio_menu_tone_generator_volume;
    }

    else {
        izquierdo -=audio_menu_tone_generator_volume;
        derecho -=audio_menu_tone_generator_volume;
    }

    //Y /2 para mezclarlos adecuadamente
    izquierdo /=2;
    derecho /=2;

    *valor_sonido_izquierdo=izquierdo;
    *valor_sonido_derecho=derecho;


}

//Para el detector de silencio en modo experimental, para el ay player
//Si valores enviados son iguales al anterior, asumimos posible silencio

char previous_valor_sonido_izquierdo,previous_valor_sonido_derecho;

static int audio_contador_remuestreo_60hz=0;

void audio_send_stereo_sample(char valor_sonido_izquierdo,char valor_sonido_derecho)
{

	int limite_buffer_audio;
	int enviar_muestra=1;

	limite_buffer_audio=AUDIO_BUFFER_SIZE*2;

	//printf ("inicial %d\n",valor_sonido_izquierdo);

	if (audio_resample_1bit.v) {

		audio_function_resample_1bit(&valor_sonido_izquierdo,&valor_sonido_derecho);

		//printf ("final %d\n",valor_sonido_izquierdo);

	}

    //Mezclarlo con los tonos de menu
    if (audio_menu_tone_generator_active.v) {
        audio_menu_tone_generator_get_output(&valor_sonido_izquierdo,&valor_sonido_derecho);
        audio_menu_tone_generator_timer_event();
        reset_silence_detection_counter();
    }

	//A 60 Hz, 6 frames de 262 lineas generan 1572 muestras, pero el buffer
	//solo admite 1560 (5 frames de 312 lineas). Como 1572/1560=131/130,
	//se deben convertir cada 131 muestras generadas en 130 muestras de salida.
	//Fusionar una de cada 131 con la anterior no es un remuestreo perfecto,
	//pero es la solucion mas sencilla y evita cambiar la frecuencia de audio
	//de 15600 Hz a 15720 Hz (262 lineas * 60 frames) en todos los drivers.
	if (machine_60hz.v) {
		audio_contador_remuestreo_60hz++;

		if (audio_contador_remuestreo_60hz>=131) {
			audio_contador_remuestreo_60hz=0;

			if (audio_buffer_indice>=2) {
				audio_buffer[audio_buffer_indice-2]=((int)audio_buffer[audio_buffer_indice-2]+valor_sonido_izquierdo)/2;
				audio_buffer[audio_buffer_indice-1]=((int)audio_buffer[audio_buffer_indice-1]+valor_sonido_derecho)/2;
				enviar_muestra=0;
			}
		}
	}
	else {
		audio_contador_remuestreo_60hz=0;
	}

	if (enviar_muestra) {
		//Buffer lleno y el envio por temporizador aun no ha
		//llegado: enviarlo ahora en vez de sobrescribir la
		//ultima muestra y perder el resto de la senal
		if (audio_buffer_indice>=limite_buffer_audio-2) {
			audio_flush_playback_buffer();
		}
		audio_buffer[audio_buffer_indice]=valor_sonido_izquierdo;
		audio_buffer[audio_buffer_indice+1]=valor_sonido_derecho;

		if (audio_buffer_indice<limite_buffer_audio-2) {
			audio_buffer_indice+=2;
		}
	}
	//else {
	//	printf ("NO. %d %d\n",audio_buffer_indice,limite_buffer_audio-2);
	//	printf("ultimos: %d %d\n",audio_buffer[audio_buffer_indice],audio_buffer[audio_buffer_indice+1]);
	//	printf("anteriores: %d %d\n",audio_buffer[audio_buffer_indice-2],audio_buffer[audio_buffer_indice-1]);
	//}

    //Si valor actual es mismo que el anterior, asumimos silencio
    //Y siempre que no este en pausa
    if (previous_valor_sonido_izquierdo==valor_sonido_izquierdo && previous_valor_sonido_derecho==valor_sonido_derecho && ay_player_paused.v==0) {
        ay_player_silence_detection_counter++;
    }
    else {
        ay_player_silence_detection_counter=0;
    }

    previous_valor_sonido_izquierdo=valor_sonido_izquierdo;
    previous_valor_sonido_derecho=valor_sonido_derecho;

}

void audio_send_mono_sample(char valor_sonido)
{
	audio_send_stereo_sample(valor_sonido,valor_sonido);
}


void audiodac_send_sample_value(z80_byte value)
{
	audiodac_last_value_data=value;
	reset_silence_detection_counter();
}

const char *audio_get_chip_info_string_ay="General Instrument AY-3-8910";
const char *audio_get_chip_info_string_intel="Intel 8049";
const char *audio_get_chip_info_string_sn="Texas Instruments SN76489AN";
const char *audio_get_chip_info_string_philips="Philips SAA 1099";
const char *audio_get_chip_info_string_none="";

const char *audio_get_chip_name(void)
{
    if (sn_chip_present.v) {
		return audio_get_chip_info_string_sn;
	}

	else if (i8049_chip_present) {
		return audio_get_chip_info_string_intel;
	}

    else if (MACHINE_IS_SAM) {
        return audio_get_chip_info_string_philips;
    }

	else if (ay_chip_present.v) {
		return audio_get_chip_info_string_ay;
	}

    else {
        return audio_get_chip_info_string_none;
    }
}

//Funciones midi

//Convierte valor entero en variable length. Se devuelve en el orden tal cual tiene que ir en destino
//Devuelve longitud en bytes
int util_int_variable_length(unsigned int valor,z80_byte *destino)
{

    //Controlar rango maximo
    if (valor>0x0FFFFFFF) valor=0x0FFFFFFF;

    //Inicializarlo a cero
    //destino[0]=destino[1]=destino[2]=destino[3]=0;
    int longitud=1;

    //Lo metemos temporalmente ahi
    unsigned int final=0;

    final=valor & 0x7F;

    do {
        valor=valor>>7;
        if (valor) {
            final=final<<8;
            final |=(valor & 0x7f);
            final |=128;
            longitud++;
        }
    } while (valor);

    //Y lo metemos en buffer destino
    int i;
    for (i=0;i<longitud;i++) { //maximo 4 bytes, por si acaso
        z80_byte valor_leer=final & 0xFF;
        final=final>>8;

        destino[i]=valor_leer;
    }

    return longitud;


}




//Meter cabecera archivo mid. Retorna longitud en bytes
int mid_mete_cabecera(z80_byte *midi_file,int pistas,int division)
{

    //cabecera
    memcpy(midi_file,"MThd",4);



    //Valor 6
    midi_file[4]=0;
    midi_file[5]=0;
    midi_file[6]=0;
    midi_file[7]=6;

    //Formato
    midi_file[8]=0;
    midi_file[9]=1;

    //Pistas. This is a 16-bit binary number, MSB first.
    midi_file[10]=(pistas>>8) & 0xFF;
    midi_file[11]=pistas & 0xFF;


    //Division. Ticks per quarter note (negra?)
    //int division=50; //96; //lo que dura la negra. hacemos 50 para 1/50s

    midi_file[12]=0x00;
    midi_file[13]=division;

	return 14;
}

//Pone inicio pista. Retorna longitud bloque
//Posteriormente habra que poner longitud del bloque en (mem+4)
int mid_mete_inicio_pista(z80_byte *mem,int division)
{

      //Pista
    memcpy(mem,"MTrk",4);
    int indice=4;

    //int notas=7;

    //longitud eventos. meter cuando se finalice pista
    indice +=4;


    //Time signature
    //4 bytes; 4/4 time; 24 MIDI clocks/click, 8 32nd notes/ 24 MIDI clocks (24 MIDI clocks = 1 crotchet = 1 beat)
    //El 0 del principio es el deltatime
    unsigned char midi_clocks=0x18; //24=96/4

    midi_clocks=division/4;

	//un poco mas lento
	//midi_clocks /=4;

    unsigned char midi_time_signature[]={0x00,0xFF,0x58,0x04,0x04,0x02,midi_clocks,0x08};
    memcpy(&mem[indice],midi_time_signature,8);
    indice +=8;

    //Tempo
    //3 bytes: 500,000 usec/ quarter note = 120 beats/minute
    //El 0 del principio es el deltatime
	int tempo=500000;
	tempo*=2;



    unsigned char midi_tempo[]={0x00,0xFF,0x51,0x03,0x07,0xA1,0x20};
	midi_tempo[4]=(tempo>>16)&0xFF;
	midi_tempo[5]=(tempo>>8)&0xFF;
	midi_tempo[6]=(tempo)&0xFF;
    memcpy(&mem[indice],midi_tempo,7);
    indice +=7;

	//Y texto de ZEsarUX en cada pista
	//FF 03 : Sequence/Track Name
	char *midi_zesarux_message="\x00\xff\x03\x1b" "Created on ZEsarUX emulator"; //27=0x1B
	int longitud_bloque=27+4;

    memcpy(&mem[indice],midi_zesarux_message,longitud_bloque);
    indice +=longitud_bloque;

	return indice;

}

//Devuelve longitud en bytes
int mid_mete_evento_final_pista(unsigned char *mem)
{

    int indice=0;

    //Evento al momento
    mem[indice++]=0;


    mem[indice++]=0xFF;
    mem[indice++]=0x2F;
    mem[indice++]=0x00;

    return indice;

}

//Mete los 4 bytes que indican longitud de pista
//mem apunta a inicio de cabecera pista "MTrk"
//longitud es todo el bloque de pista, desde MTrk hasta despues del evento de final de pista
void mid_mete_longitud_pista(z80_byte *mem,int longitud)
{
	    //Meter longitud eventos
    int longitud_eventos=longitud-4-4; //evitar los 4 bytes que indican precisamente longitud y los 4 de "Mtrk"

	int puntero_longitud_pista=4;

    //longitud eventos. meter al final
    mem[puntero_longitud_pista++]=(longitud_eventos>>24) & 0xFF;
    mem[puntero_longitud_pista++]=(longitud_eventos>>16) & 0xFF;
    mem[puntero_longitud_pista++]=(longitud_eventos>>8) & 0xFF;
    mem[puntero_longitud_pista++]=(longitud_eventos  ) & 0xFF;
}


//Mete nota mid. Devuelve longitud en bytes
int mid_mete_instrumento(z80_byte *mem,int silencio_anterior,int canal_midi,z80_byte instrumento)
{

    int indice=0;

    indice +=util_int_variable_length(silencio_anterior,&mem[indice]);

    mem[indice++]=0xC0 | (canal_midi & 0xf);
    mem[indice++]=instrumento;
    //mem[indice++]=0; //no usado


    return indice;
}

//Mete nota mid. Devuelve longitud en bytes
int mid_mete_nota(z80_byte *mem,int silencio_anterior,int duracion,int canal_midi,int keynote,int velocity)
{

    int indice=0;

    unsigned int deltatime=duracion;



    //Evento note on. meter silencio anterior
    //mem[indice++]=0;
    indice +=util_int_variable_length(silencio_anterior,&mem[indice]);


    //int canal_midi=0;
    unsigned char noteonevent=(128+16) | (canal_midi & 0xf);


    mem[indice++]=noteonevent;
    mem[indice++]=keynote & 127;
    mem[indice++]=velocity & 127;



    //Evento note off
    int longitud_delta=util_int_variable_length(deltatime,&mem[indice]);
    indice +=longitud_delta;


    unsigned char noteoffevent=(128) | (canal_midi & 0xf);

    mem[indice++]=noteoffevent;
    mem[indice++]=keynote & 127;
    mem[indice++]=velocity & 127;

    return indice;
}



//Notas anteriores sonando, 3 canales
char mid_nota_sonando[MAX_AY_CHIPS*3][4];


int mid_nota_sonando_duracion[MAX_AY_CHIPS*3];


//Puntero a inicio pista de cada canal
int mid_inicio_pista[MAX_AY_CHIPS*3];

//Indice actual en cada buffer destino
int mid_indices_actuales[MAX_AY_CHIPS*3];


//Silencios acumulados en cada canal
int mid_silencios_acumulados[MAX_AY_CHIPS*3];

//cambios de instrumento
int mid_cambiado_instrumento[MAX_AY_CHIPS*3];

//instrumento seleccionado en mid
z80_byte mid_instrument=0;


int mid_parm_division=50;


z80_byte *mid_memoria_export[MAX_AY_CHIPS*3];//3 canales


z80_bit mid_is_recording={0};

z80_bit mid_is_paused={0};

char mid_export_file[PATH_MAX];

int mid_chips_al_start=1;

//Para saber si se ha grabado algo, para menu
//int mid_record_at_least_one=0;

//Para estadistica
int mid_notes_recorded=0;

//Dice que ya se han finalizado las pistas, metiendo cabecera de final y longitud de pistas
z80_bit mid_flush_finished_tracks={0};


//Permite grabar canales que sean tono+ruido, en exportar a .mid
z80_bit mid_record_noisetone={0};


//Permite enviar canales que sean tono+ruido, en midi output
z80_bit midi_output_record_noisetone={0};

void mid_reset_export_buffers(void)
{
	//Poner todos bufferes a null para decir que no estan asignados
	int i;

	for (i=0;i<MAX_AY_CHIPS*3;i++) {
		mid_memoria_export[i]=NULL;
	}
}

//Dice de todos los bufferes de canales cuanto esta ocupado el que mas
int mid_max_buffer(void)
{

	//Poner todos bufferes a null para decir que no estan asignados
	int maximo=0;
	int i;

	int total_canales;

	total_canales=3*mid_chips_al_start;

	for (i=0;i<total_canales;i++) {
		if (mid_indices_actuales[i]>maximo) maximo=mid_indices_actuales[i];
	}

	return maximo;

}

//Indicar que las siguientes notas de todos los canales llevarán asociados un cambio de instrumento
void mid_set_cambio_instrumento(void)
{

	int total_pistas=3*mid_chips_al_start;

    int canal;
    for (canal=0;canal<total_pistas;canal++) {
        mid_cambiado_instrumento[canal]=0;
    }
}

void mid_initialize_export(void)
{

	mid_chips_al_start=ay_retorna_numero_chips();
	mid_flush_finished_tracks.v=0;
	mid_notes_recorded=0;

	int total_pistas=3*mid_chips_al_start;

			int canal;
			for (canal=0;canal<total_pistas;canal++) {


				//Metemos cabecera bloque
				int indice=0;


				//int pistas=3;

				//Cabecera archivo
				//indice +=mid_mete_cabecera(&mid_memoria_export[canal][indice],pistas,division);

				//Si esta NULL, asignar
				if (mid_memoria_export[canal]==NULL) {

					mid_memoria_export[canal]=malloc(MAX_MID_EXPORT_BUFFER);

					if (mid_memoria_export[canal]==NULL) cpu_panic("Can not allocate mid export buffer");

				}


				//Inicio pista
				mid_inicio_pista[canal]=indice; //TODO: esto es 0 siempre

				indice +=mid_mete_inicio_pista(&mid_memoria_export[canal][indice],mid_parm_division);
				mid_indices_actuales[canal]=indice;

				mid_silencios_acumulados[canal]=0;

				//Al principio decimos que hay un silencio sonando. De 1/50 s
				mid_nota_sonando[canal][0]=0;

				mid_nota_sonando_duracion[canal]=1;

				//Decir que no ha sonado aun ninguna noda
				//mid_record_at_least_one=0;


			}

    mid_set_cambio_instrumento();


}

int mid_has_been_initialized(void)
{
	//Solo con que el primer buffer apunte a algun sitio
	if (mid_memoria_export[0]!=NULL) return 1;
	else return 0;
}

void mid_export_put_cambio_instrumento(int canal)
{


	//Leer indice actual
	int indice=mid_indices_actuales[canal];


    //Si hay cambio instrumento
    if (mid_cambiado_instrumento[canal]==0) {
        debug_printf(VERBOSE_INFO,"Sending instrument change .mid event: channel: %d instrument: %s",
                    canal,midi_instrument_list[mid_instrument]);
        //printf("indice antes: %d\n",indice);
        //En tiempo 0. simultaneamente con anterior evento (un note on)
        indice +=mid_mete_instrumento(&mid_memoria_export[canal][indice],0,canal,mid_instrument);
        //printf("indice despues: %d\n",indice);
        mid_cambiado_instrumento[canal]=1;
    }


	//Guardar indice
	mid_indices_actuales[canal]=indice;

}


void mid_export_put_note(int canal,char *nota,int duracion)
{
	//Si era silencio
	if (nota[0]==0) {
		//Acumular silencio para siguiente nota y volver
		mid_silencios_acumulados[canal]=duracion;
		return;
	}


	//Si no habia sonado nada aun, no meter silencio acumulado, resetearlos todos a cero
	//Para no grabar silencios del principio
	//Esto NO va bien
	/*if (!mid_notes_recorded) {
			int total_pistas=3*mid_chips_al_start;

			int canal;
			for (canal=0;canal<total_pistas;canal++) {
				//Acumulados tienen que ser todos iguales
				//printf ("acumulado %d\n",mid_silencios_acumulados[canal]);
				mid_silencios_acumulados[canal]=0;
			}
	}*/


	mid_notes_recorded++;

	//Leer indice actual
	int indice=mid_indices_actuales[canal];

	//Comprobar si se acerca al final del buffer, en ese caso error y dejar de grabar
	if (indice>=MAX_MID_EXPORT_BUFFER-128) {
		mid_is_recording.v=0;
		debug_printf (VERBOSE_ERR,"Error exporting to MID. Memory buffer full. Stopping recording");
		return;
	}


	//Obtener nota
	int nota_numero=get_mid_number_note(nota);

	if (nota_numero<0) {
		//Nota invalida. no se deberia llegar aqui nunca
		debug_printf (VERBOSE_DEBUG,"Invalid note %s",nota);
		return;
	}

	debug_printf (VERBOSE_DEBUG,"Adding note %d in channel %d silence before %d length %d",nota_numero,canal,mid_silencios_acumulados[canal],duracion);

	indice +=mid_mete_nota(&mid_memoria_export[canal][indice],mid_silencios_acumulados[canal],duracion,canal,nota_numero,0x40);


	//Ya no hay silencio acumulado
	mid_silencios_acumulados[canal]=0;


	//Guardar indice
	mid_indices_actuales[canal]=indice;


    //Y enviamos cambio de instrumento si conviene
    //mid_export_put_cambio_instrumento(canal);

}





//Cierra pistas y graba a disco
void mid_flush_file(void)
{

	//if (temp_desactivado_mid) return ;

	//Cerrar pistas
	int canal;

	if (mid_flush_finished_tracks.v==0) {

		//printf ("Cerrando pistas\n");

		mid_flush_finished_tracks.v=1;

		for (canal=0;canal<3*mid_chips_al_start;canal++) {
			int indice=mid_indices_actuales[canal];
			//Final de pista
			indice +=mid_mete_evento_final_pista(&mid_memoria_export[canal][indice]);

			int inicio_pista=mid_inicio_pista[canal];

			//Indicar longitud de pista
			int longitud_pista=indice-inicio_pista;

			mid_mete_longitud_pista(&mid_memoria_export[canal][inicio_pista],longitud_pista);

			//Guardar indice
			mid_indices_actuales[canal]=indice;

		}


	}


	//Generar cabecera
	z80_byte cabecera_midi[256];

	//Escribir todas las pistas
	int pistas=3*mid_chips_al_start;

	//Cabecera archivo
	int division=mid_parm_division;
	int longitud_cabecera=mid_mete_cabecera(cabecera_midi,pistas,division);

	//Abrir archivo. Grabar cabecera y grabar las 3 pistas


	//Grabar a disco
FILE *ptr_midfile;

     ptr_midfile=fopen(mid_export_file,"wb");
     if (!ptr_midfile) {
                        debug_printf(VERBOSE_ERR,"Can not write midi file");
                        return;
      }

	//la cabecera
    fwrite(cabecera_midi, 1, longitud_cabecera, ptr_midfile);




	//cada pista
	for (canal=0;canal<pistas;canal++) {
		int longitud_pista=mid_indices_actuales[canal];
		debug_printf (VERBOSE_DEBUG,"Writing Channel %d length %d",canal,longitud_pista);
		fwrite(mid_memoria_export[canal], 1, longitud_pista, ptr_midfile);
	}


      fclose(ptr_midfile);

}

//Evento de frame
void mid_frame_event(void)
{

	if (mid_is_recording.v==1 && mid_is_paused.v==0) {





		int chip;


			char nota[4];


		for (chip=0;chip<mid_chips_al_start;chip++) {
			int canal;
			for (canal=0;canal<3;canal++) {


				int freq=audio_retorna_frecuencia_canal(canal,chip);


				sprintf(nota,"%s",get_note_name(freq) );



				//int reg_tono;

				//Si canales no suenan como tono, o volumen 0 meter cadena vacia en nota
				int suena_nota=0;

                //tema de ruido solo con chip AY
                if (ay_chip_present.v) {

                        //TODO: no mirar tono aqui
                    //int reg_vol;

                    //reg_vol=8+canal;

                    int mascara_mezclador=1|8;
                    int valor_esperado_mezclador=8; //Esperamos por defecto no ruido (bit3 a 1) y tono (bit0 a 0)

                    int valor_esperado_mezclador_tonoruido=0; //Canal con tono y ruido (bit3 a 0) y tono (bit0 a 0)


                    /*
                    1xx1 -> no tono ni ruido
                    0xx1 -> ruido

                    0xx0 -> ruido+tono
                    1xx0 -> tono
                    */


                    if (canal>0) {
                        mascara_mezclador=mascara_mezclador<<canal;
                        valor_esperado_mezclador=valor_esperado_mezclador<<canal;
                    }





                    if ( (ay_retorna_mixer_register(chip) &mascara_mezclador)==valor_esperado_mezclador) suena_nota=1; //Solo tono

                    //Se permite tono y ruido?
                    if (mid_record_noisetone.v) {
                        if ( (ay_retorna_mixer_register(chip) &mascara_mezclador)==valor_esperado_mezclador_tonoruido) {
                            suena_nota=1;
                            //printf ("tonoruido\n");
                        }
                    }

                }

                else {
                    //Para el resto de chips asumimos que si hay sonido
                    suena_nota=1;
                }

				//Pero si no hay volumen, no hay nota
				//if (ay_3_8912_registros[chip][reg_vol]==0) suena_nota=0;


                if (!audio_si_canal_tono(chip,canal)) {
                    //printf("audio to piano silencio canal %d\n",canal);
                    suena_nota=0;
                }

				if (!suena_nota) nota[0]=0;





				int canal_final=3*chip+canal;

				//Comparar si igual o anterior
				if (!strcasecmp(nota,mid_nota_sonando[canal_final])) {
					mid_nota_sonando_duracion[canal_final]++;
					//printf ("nota igual [%s] duracion [%d]\n",
					//nota,mid_nota_sonando_duracion[canal]);
				}
				else {

					//printf ("nota diferente canal %d. anterior [%s] duracion %d\n",canal_final,mid_nota_sonando[canal_final],mid_nota_sonando_duracion[canal_final]);


					//printf ("nota diferente canal %d. nueva [%s]\n",canal_final,nota);

					//Metemos nota.
                    //Antes indicamos cambio de instrumento si conviene
                    mid_export_put_cambio_instrumento(canal_final);

					mid_export_put_note(canal_final,mid_nota_sonando[canal_final],mid_nota_sonando_duracion[canal_final]);

					mid_nota_sonando_duracion[canal_final]=1;
					strcpy(mid_nota_sonando[canal_final],nota);
				}
			}

		}

	}



}


void midi_output_frame_event(void)
{

	audio_midi_output_frame_event();
}


enum AUDIO_MIDI_RAW_PARSER_STATUS {
	MIDI_STATUS_UNKNOWN,
	MIDI_STATUS_RECEIVING_DATA
	/*,
	MIDI_STATUS_RECEIVED_DATA*/
};

//Estado inicial
enum AUDIO_MIDI_RAW_PARSER_STATUS audio_midi_raw_parse_estado=MIDI_STATUS_UNKNOWN;

//Estado que lee desde el post
enum AUDIO_MIDI_RAW_PARSER_STATUS audio_midi_raw_parse_estado_next=MIDI_STATUS_UNKNOWN;


#define MAX_AUDIO_MIDI_RAW_PARSER_ARRAY 256

z80_byte audio_midi_raw_parse_array[MAX_AUDIO_MIDI_RAW_PARSER_ARRAY];

//Indice al array de bytes recibidos
int audio_midi_raw_parse_indice=0;


#define MAX_MIDI_STATUS_COMMAND_TEXT 128

void audio_midi_raw_get_status_name(z80_byte value,char *destination)
{
	//Retorna nombre para el status. Maximo MAX_MIDI_STATUS_COMMAND_TEXT
	if      ( (value & 0xF0) == 0x80 ) sprintf(destination,"Note off channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0x90 ) sprintf(destination,"Note on channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0xA0 ) sprintf(destination,"Key pressure channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0xB0 ) sprintf(destination,"Controller change channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0xC0 ) sprintf(destination,"Program change channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0xD0 ) sprintf(destination,"Channel pressure channel %d",value & 0xF);
	else if ( (value & 0xF0) == 0xE0 ) sprintf(destination,"Pitch blend channel %d",value & 0xF);

	else if (  value         == 0xF0 ) strcpy(destination,"System Exclusive");

	else if (  value         == 0xF2 ) strcpy(destination,"Song Position");
	else if (  value         == 0xF3 ) strcpy(destination,"Song Select");

	else if (  value         == 0xF5 ) strcpy(destination,"Unofficial Bus Select");
	else if (  value         == 0xF6 ) strcpy(destination,"Tune Request");
	else if (  value         == 0xF7 ) strcpy(destination,"End of System Exclusive");
	else if (  value         == 0xF8 ) strcpy(destination,"Timing Trick");

	else if (  value         == 0xFA ) strcpy(destination,"Start Song");
	else if (  value         == 0xFB ) strcpy(destination,"Continue Song");
	else if (  value         == 0xFC ) strcpy(destination,"Stop Song");

	else if (  value         == 0xFE ) strcpy(destination,"Active Sensing");
	else if (  value         == 0xFF ) strcpy(destination,"System Reset");


	else sprintf(destination,"Unknown status byte: %02XH",value);
}

//Parsear byte midi y saber si es de status o data, llevar conteo de mensajes finalizados etc
//Retorna el siguiente estado que tiene que procesar el _post
void audio_midi_raw_parse_value(z80_byte value)
{
	if (value & 128) {
		//printf ("audio_midi_raw_parse_value: is a status byte\n");


		switch (audio_midi_raw_parse_estado) {
			//Si estamos en estado desconocido, pasar a MIDI_STATUS_RECEIVING_DATA
			case MIDI_STATUS_UNKNOWN:
				//printf ("Pasando a MIDI_STATUS_RECEIVING_DATA\n");
				audio_midi_raw_parse_indice=0;
				audio_midi_raw_parse_array[audio_midi_raw_parse_indice++]=value;

				audio_midi_raw_parse_estado=MIDI_STATUS_RECEIVING_DATA;
			break;

			case MIDI_STATUS_RECEIVING_DATA:
				//Recibimos byte de status mientras recibiamos datos. Finalizar
				//printf ("Received status byte while receiving data. Starting a new command. Previous command lenght: %d\n",audio_midi_raw_parse_indice);


				/*
				//Todo esto solo es debug
				char buf_status_mensaje[MAX_MIDI_STATUS_COMMAND_TEXT];

				audio_midi_raw_get_status_name(audio_midi_raw_parse_array[0],buf_status_mensaje);


				//Meter data bytes en una string para escribirlo luego
				//3 caracteres por cada byte. Y 1 de final de string
				char buf_data_mensaje[MAX_AUDIO_MIDI_RAW_PARSER_ARRAY*3+1];

				int i;
				int destino_string=0;
				for (i=1;i<audio_midi_raw_parse_indice;i++) {
					sprintf(&buf_data_mensaje[destino_string],"%02X ",audio_midi_raw_parse_array[i]);

					destino_string +=3;
				}
				printf ("Previous message was: [%s] Data: [%s]\n",buf_status_mensaje,buf_data_mensaje);

				//Debug en el caso de noteon/off

				if ( (audio_midi_raw_parse_array[0] & 0xF0) == 0x80 ||
				     (audio_midi_raw_parse_array[0] & 0xF0) == 0x90
					 ) {
					int i;
					for (i=1;i<audio_midi_raw_parse_indice;i+=2) {
						printf ("Notes: %s\n",get_note_name_by_index(audio_midi_raw_parse_array[i]));
					}
				}

				//Fin Debug
				*/

				audio_midi_raw_parse_indice=0;
				audio_midi_raw_parse_array[audio_midi_raw_parse_indice++]=value;

				audio_midi_raw_parse_estado=MIDI_STATUS_RECEIVING_DATA;
			break;

			/*case MIDI_STATUS_RECEIVED_DATA:
				//esto se actuara en el post
			break;*/
		}
	}

	else {
		//printf ("audio_midi_raw_parse_value: is a data byte\n");

		switch (audio_midi_raw_parse_estado) {
			case MIDI_STATUS_UNKNOWN:
				//printf ("Receiving a data byte while in unknown state. Discarding\n");
			break;

			// Pues seguimos recibiendo datos
			case MIDI_STATUS_RECEIVING_DATA:
				//printf ("Receiving a data byte while in receiving state. Adding it\n");

				if (audio_midi_raw_parse_indice!=MAX_AUDIO_MIDI_RAW_PARSER_ARRAY) {
					audio_midi_raw_parse_array[audio_midi_raw_parse_indice++]=value;
				}

				else {
					//printf ("Reached the end of audio_midi_raw_parse_array. Not adding it!\n");
				}
			break;

			/*case MIDI_STATUS_RECEIVED_DATA:

			break;*/
		}

	}
}

z80_byte last_audio_midi_output_raw_value=0;

z80_byte get_last_audio_midi_output_raw_value(void)
{
    return last_audio_midi_output_raw_value;
}

void audio_midi_output_raw(z80_byte value)
{

    last_audio_midi_output_raw_value=value;

	if (audio_midi_output_initialized==0) return;



#ifdef COMPILE_COREAUDIO
		coreaudio_mid_raw_send(value);

#endif

#ifdef COMPILE_ALSA
alsa_midi_raw(value);
#endif


#ifdef MINGW



windows_midi_raw(value);


audio_midi_raw_parse_value(value);
#endif




}

struct s_status_midi_out status_midi_out_channels[256];

void init_status_midi_out_channels(void)
{
    int i;

    for (i=0;i<256;i++) status_midi_out_channels[i].note_on=0;
}

//TODO: windows y coreaudio siempre usan canal 0. Mientras que alsa si que tiene canales distintos
int audio_midi_output_note_on(unsigned char channel, unsigned char note)
{
    //Nota mayor que 127 no tiene sentido en midi, en teoria solo usa 7 bits
    if (note>127) return 0;

    status_midi_out_channels[channel].note_on=1;
    status_midi_out_channels[channel].note=note;

	#ifdef COMPILE_ALSA
	return alsa_note_on(channel,note,ALSA_MID_VELOCITY);
	#endif


	#ifdef COMPILE_COREAUDIO
	return coreaudio_note_on(channel,note,127);
	#endif

	#ifdef MINGW
	return windows_note_on(channel,note,127);
	#endif
}

int audio_midi_output_note_off(unsigned char channel, unsigned char note)
{
    //Nota mayor que 127 no tiene sentido en midi, en teoria solo usa 7 bits
    if (note>127) return 0;

    status_midi_out_channels[channel].note_on=0;

	#ifdef COMPILE_ALSA
	return alsa_note_off(channel,note,ALSA_MID_VELOCITY);
	#endif


	#ifdef COMPILE_COREAUDIO
	return coreaudio_note_off(channel,note,127);
	#endif

	#ifdef MINGW
	return windows_note_off(channel,note,127);
	#endif
}


//Cambio de instrumento en todos los canales
int audio_midi_set_instrument(unsigned char instrument)
{
	#ifdef COMPILE_ALSA
	return alsa_change_instrument(instrument);
	#endif


	#ifdef COMPILE_COREAUDIO
	return coreaudio_change_instrument(instrument);
	#endif

	#ifdef MINGW
	return windows_change_instrument(instrument);
	#endif
}



void audio_midi_output_flush_output(void)
{
	#ifdef COMPILE_ALSA
	alsa_midi_output_flush_output();
	#endif

	#ifdef COMPILE_COREAUDIO
	coreaudio_midi_output_flush_output();
	#endif

	#ifdef MINGW
	windows_midi_output_flush_output();
	#endif
}


void audio_midi_output_reset(void)
{
	#ifdef COMPILE_ALSA
	alsa_midi_output_reset();
	#endif

	#ifdef COMPILE_COREAUDIO
	coreaudio_midi_output_reset();
	#endif

	#ifdef MINGW
	windows_midi_output_reset();
	#endif
}

//Notas anteriores sonando, 3 canales
char midi_output_nota_sonando[MAX_AY_CHIPS*3][4];

//Puerto y cliente, para diferentes drivers
int audio_midi_client=0;
int audio_midi_port=0;
//Client solo es usado por alsa
//Port lo utilizan alsa y windows

char audio_raw_midi_device_out[MAX_AUDIO_RAW_MIDI_DEVICE_OUT]="hw:0,0";

//de momento usado en Linux
int audio_midi_raw_mode=1;


void audio_midi_output_finish(void)
{

	//Aqui no se puede entrar desde menu, pero si al finalizar ZEsarUX, y podria intentar activarse cuando no hay dichos drivers disponibles
	if (!audio_midi_available()) return;


	//No hay nada que finalizar?
	if (!audio_midi_output_initialized) return;

	DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: Closing midi output");

#ifdef COMPILE_ALSA

	alsa_mid_finish_all();

#endif

#ifdef COMPILE_COREAUDIO

	coreaudio_mid_finish_all();

#endif


#ifdef MINGW

	windows_mid_finish_all();

#endif
}

//Dice si esta disponible midi, cuando es en windows, o con coreaudio compilado, o con alsa compilado
int audio_midi_available(void)
{
#ifdef COMPILE_ALSA
		return 1;
#endif

#ifdef COMPILE_COREAUDIO
		return 1;
#endif


#ifdef MINGW
		return 1;
#endif

	//Cualquier otro caso, no disponible
	return 0;

}


//Devuelve 1 si error
int audio_midi_output_init(void)
{

    init_status_midi_out_channels();

	//Aqui no se puede entrar desde menu, pero si desde command line, y podria intentar activarse cuando no hay dichos drivers disponibles
	if (!audio_midi_available()) return 0;


	DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: Initializing midi output");

#ifdef COMPILE_ALSA


	if (alsa_mid_initialize_all()) {
		return 1;
	}

#endif

#ifdef COMPILE_COREAUDIO
	if (coreaudio_mid_initialize_all()) {
		return 1;
	}
#endif


#ifdef MINGW
	if (windows_mid_initialize_all()) {
		return 1;
	}
#endif


	//printf ("Inicializado midi\n");
	audio_midi_output_initialized=1;



    int total_pistas=3*MAX_AY_CHIPS;

	//mid_chips_al_start=ay_retorna_numero_chips();

	int canal;
	for (canal=0;canal<total_pistas;canal++) {

                                //Al principio decimos que hay un silencio sonando
                                midi_output_nota_sonando[canal][0]=0;


	}


	return 0;



}

int audio_midi_output_initialized=0;

void audio_midi_output_beeper(char *nota_a)
{
	   audiobuffer_stats audiostats;
        audio_get_audiobuffer_stats(&audiostats);


        int frecuencia=audiostats.frecuencia;

		//printf ("frecuencia %d\n",frecuencia);



			int freq_a=frecuencia;

		//alteramos frecuencia para que no considere los 4 bits inferiores, para "redondear" un poco
		//freq_a &=(65535-7);


			//char nota_a[4];
			sprintf(nota_a,"%s",get_note_name(freq_a) );

			//Si no hay sonido, suele dar frecuencia 5 o menos
			if (freq_a<=5) nota_a[0]=0;
}

int contador_nota_igual_beeper=0;
char nota_beeper_anterior[4]="";

//Retorna numero de chips de sonido, para el tipo activo,
//o sea, si es maquina con chip SN, retorna 1
//o sea, si es maquina con chip de QL, retorna 1
//si es maquina con chip AY, retornara el numero de chips AY segun el setting activo
int audio_get_total_chips(void)
{
	int total_chips=ay_retorna_numero_chips();

	if (sn_chip_present.v) total_chips=1;

    if (i8049_chip_present) total_chips=1;

    return total_chips;

}

int audio_retorna_frecuencia_canal(int canal,int chip)
{
    int freq;

    if (sn_chip_present.v) {
        freq=sn_retorna_frecuencia(canal);
    }


    else if (i8049_chip_present && !menu_ay_registers_ql_selected_ay) {
        if (canal==0) freq=ql_ipc_get_frecuency_sound_current_pitch();
        else freq=0;

    }

    else {
        freq=ay_retorna_frecuencia(canal,chip);
    }

    return freq;
}

//dice si un canal del chip de sonido tiene tono habilitado
//0: no tiene tono
//1: tiene tono
int audio_si_canal_tono(int chip,int canal)
{
    //Si canales no suenan como tono, o volumen 0 meter cadena vacia en nota
    if (sn_chip_present.v) {
        if (canal==0) {
            if ((sn_chip_registers[6] & 15)==15) return 0;
            else return 1;
        }
        if (canal==1) {
            if ((sn_chip_registers[7] & 15)==15) return 0;
            else return 1;
        }
        if (canal==2) {
            if ((sn_chip_registers[8] & 15)==15) return 0;
            else return 1;
        }
        //otra cosa, 0
        return 0;

    }

    else if (i8049_chip_present && !menu_ay_registers_ql_selected_ay) {
        if (canal==0) {
            if (!ql_audio_playing) {
                return 0;
            }
            else {
                return 1;

            }
        }

        //otra cosa, 0
        return 0;

    }

    else {
        if (canal==0) {
            if (ay_3_8912_registros[chip][7]&1 || ay_3_8912_registros[chip][8]==0) return 0;
            else return 1;
        }
        if (canal==1) {
            if (ay_3_8912_registros[chip][7]&2 || ay_3_8912_registros[chip][9]==0) return 0;
            else return 1;
        }
        if (canal==2) {
            if (ay_3_8912_registros[chip][7]&4 || ay_3_8912_registros[chip][10]==0) return 0;
            else return 1;
        }

        //otra cosa, 0
        return 0;
    }

    //otra cosa, 0
    return 0;
}

void audio_midi_output_frame_event(void)
{

	if (audio_midi_output_initialized==0) return;


		int chip;


		char nota[4];

        //printf("event output midi\n");


		for (chip=0;chip<audio_get_total_chips();chip++) {
			int canal;
			for (canal=0;canal<3;canal++) {


				int freq=audio_retorna_frecuencia_canal(canal,chip);


				sprintf(nota,"%s",get_note_name(freq) );

                //printf("nota %s\n",nota);

				//int reg_tono;

				//Si canales no suenan como tono, o volumen 0 meter cadena vacia en nota
				int suena_nota=0;

                //tema de ruido solo con chip AY
                if (ay_chip_present.v) {

                    //TODO: no mirar tono aqui

                    //int reg_vol;

                    //reg_vol=8+canal;

                    int mascara_mezclador=1|8;
                    int valor_esperado_mezclador=8; //Esperamos por defecto no ruido (bit3 a 1) y tono (bit0 a 0)

                    int valor_esperado_mezclador_tonoruido=0; //Canal con tono y ruido (bit3 a 0) y tono (bit0 a 0)



                    /*
                    1xx1 -> no tono ni ruido
                    0xx1 -> ruido

                    0xx0 -> ruido+tono
                    1xx0 -> tono
                    */


                    if (canal>0) {
                        mascara_mezclador=mascara_mezclador<<canal;
                        valor_esperado_mezclador=valor_esperado_mezclador<<canal;
                    }





                    if ( (ay_retorna_mixer_register(chip)&mascara_mezclador)==valor_esperado_mezclador) suena_nota=1; //Solo tono

                    //Se permite tono y ruido?
                    if (midi_output_record_noisetone.v) {
                        if ( (ay_retorna_mixer_register(chip)&mascara_mezclador)==valor_esperado_mezclador_tonoruido) {
                            suena_nota=1;
                            //printf ("tonoruido\n");
                        }
                    }

                }

                else {
                    //Para el resto de chips asumimos que si hay sonido
                    suena_nota=1;
                }


				//Pero si no hay volumen, no hay nota
				//if (ay_3_8912_registros[chip][reg_vol]==0) suena_nota=0;

                if (!audio_si_canal_tono(chip,canal)) {
                    //printf("audio to piano silencio canal %d\n",canal);
                    suena_nota=0;
                }


                //TODO: hacer que suene siempre con chip SN y QL. Mejorar esto!!
                //if (sn_chip_present.v || i8049_chip_present) suena_nota=1;

				if (!suena_nota) nota[0]=0;

                //printf("nota despues filtro %s\n",nota);

				int canal_final=3*chip+canal;

				int nota_igual=0;

				if (!strcasecmp(nota,midi_output_nota_sonando[canal_final])) nota_igual=1;



				//Comparar si igual o anterior
				if (nota_igual) {
					//midi_output_nota_sonando_duracion[canal_final]++;
					//printf ("nota igual [%s] duracion [%d]\n",
					//nota,midi_output_nota_sonando_duracion[canal]);
				}
				else {

					//printf ("nota diferente canal %d. anterior [%s] duracion %d\n",canal_final,midi_output_nota_sonando[canal_final],midi_output_nota_sonando_duracion[canal_final]);


					//printf ("nota diferente canal %d. nueva [%s]\n",canal_final,nota);

					//Metemos nota
					//Note off de la anterior y note on de la actual

					//note off si no era un silencio
					if (midi_output_nota_sonando[canal_final][0]!=0) {
					    int nota_numero=get_mid_number_note(midi_output_nota_sonando[canal_final]);

					    if (nota_numero<0) {
					        //Nota invalida. no se deberia llegar aqui nunca
					        DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: Invalid note %s",midi_output_nota_sonando[canal_final]);
        				}
						else audio_midi_output_note_off(canal_final,nota_numero);
					}


					//note on si no es un silencio
					if (nota[0]!=0) {
                        DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: sending note channel %d note %s",canal_final,nota);
                    	int nota_numero=get_mid_number_note(nota);

                        if (nota_numero<0) {
                            //Nota invalida. no se deberia llegar aqui nunca
                            DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: Invalid note %s",nota);
                        }
                        else {

                            audio_midi_output_note_on(canal_final,nota_numero);

                        }
                    }




					strcpy(midi_output_nota_sonando[canal_final],nota);
				}
			}

		}



	//Y enviar todos los eventos
	audio_midi_output_flush_output();


}


//Inicio rutinas Midi Windows. Esto quiza deberia estar en un archivo aparte, tipo "windows.c"
#ifdef MINGW


// Midi code derived from work of Craig Stuart Sapp:
//
// Programmer:    Craig Stuart Sapp <craig@ccrma.stanford.edu>
// Creation Date: Sat Jan  1 20:29:45 PST 2005
// Last Modified: Sat Jan  1 20:37:28 PST 2005
// Filename:      ...midiio/doc/windowsmidi/keymidi/keymidi.c
// URL:           http://midiio.sapp.org/doc/windowsmidi/keymidi/keymidi.c
// Syntax:        C; Visual C/C++ 5/6
//
// Description:   The example program shows how to open MIDI output,
//                send a MIDI message, and close MIDI output.
//                When you press a key on the computer keyboard, a MIDI
//

HMIDIOUT windows_midi_device;
//int windows_midi_midiport=0;

typedef union
{
    DWORD word;
	BYTE data[4];

    //unsigned int word;
	//unsigned char data[4];

} windows_midi_message;

void windows_mid_add_note(windows_midi_message mensaje)
{

	//printf ("%d\n",mensaje.word);
   int flag = midiOutShortMsg(windows_midi_device, mensaje.word);
            //if (flag != MMSYSERR_NOERROR) {
            //printf("Warning: MIDI Output is not open.\n");
        // }

}



void windows_midi_output_flush_output(void)
{

   //nada

}


HMIDISTRM lphStream;

void other_windows_mid_initialize_raw(void)
{

	//LPHMIDISTRM lphStream;


//LPUINT puDeviceID;
unsigned int puDeviceID;
DWORD cMidi=1;
DWORD_PTR dwCallback=NULL;
DWORD_PTR dwInstance=NULL;
DWORD fdwOpen=CALLBACK_NULL;

puDeviceID=audio_midi_port; //que dispositivo???

//open in raw mode
MMRESULT resultado;
  resultado=midiStreamOpen(&lphStream,&puDeviceID,cMidi,dwCallback,dwInstance,fdwOpen);
  if (resultado!=MMSYSERR_NOERROR) {
char men[100];
    if (resultado==MMSYSERR_BADDEVICEID) strcpy(men,"BADDEVICEID");
    else if (resultado==MMSYSERR_INVALPARAM) strcpy(men,"INVALPARAM");
    else if (resultado==MMSYSERR_NOMEM) strcpy(men,"NOMEM");
    else sprintf(men,"error number: %d",resultado);

    debug_printf(VERBOSE_ERR,"Error opening MIDI in raw mode. %s",men);
    //return 1;
   }

midiStreamRestart(lphStream);
}

HMIDISTRM out;

void windows_mid_initialize_raw(void)
{
unsigned int device = 0;
midiStreamOpen(&out, &device, 1, NULL, 0, CALLBACK_NULL);

midiStreamRestart(out);
}

int windows_mid_initialize_all(void)
{
// Open the MIDI output port

   int flag = midiOutOpen(&windows_midi_device, audio_midi_port, 0, 0, CALLBACK_NULL);
   if (flag != MMSYSERR_NOERROR) {
      debug_printf(VERBOSE_ERR,"Error opening MIDI Output");
      return 1;
   }

//De momento nada de RAW en windows
//windows_mid_initialize_raw();

  return 0;
}

void windows_midi_output_reset(void)
{
  		windows_midi_message mensaje;

  		mensaje.data[0]=0xFF;
  		mensaje.data[1]=0;
  		mensaje.data[2]=0;
  		mensaje.data[3]=0;


				//Y envio a midi
				windows_mid_add_note(mensaje);


	midiOutReset(windows_midi_device);
}

void windows_mid_finish_all(void)
{
   // turn any MIDI notes currently playing:
   midiOutReset(windows_midi_device);

   // Remove any data in MIDI device and close the MIDI Output port
   midiOutClose(windows_midi_device);
}

void test_windows_midi_raw(z80_byte value)
{


	MIDIHDR mhdr;
mhdr.lpData = &value;
mhdr.dwBufferLength = mhdr.dwBytesRecorded = 1;
mhdr.dwFlags = 0;
midiOutPrepareHeader((HMIDIOUT)out, &mhdr, sizeof(MIDIHDR));
}

int windows_midi_raw_indice=0;

int windows_midi_raw_multibyte=0;

void windows_midi_raw(z80_byte value)
{

//No me gusta para nada este código. Lo ideal es que Windows funcionase el envio raw de eventos midi,
//pero como no va, tengo que hacer este tipo de inventos....

	/*if ( (value & 128)==0) {
		printf ("windows midi raw: byte is not status. Not sending anything\n");
		return;
	} */

	//printf ("windows_midi_raw_indice %d audio_midi_raw_parse_indice %d\n",windows_midi_raw_indice,audio_midi_raw_parse_indice);

	//Si es menor indice actual, pasar a 0
	if (audio_midi_raw_parse_indice<windows_midi_raw_indice) windows_midi_raw_indice=0;

	//Estado anterior cual es?
	if (audio_midi_raw_parse_estado==MIDI_STATUS_UNKNOWN) {
		//printf ("windows midi raw: previous state is unknown. Not sending anything\n");
		return;
	}

	int enviar=0;



	//Si es multibyte, y hay dos mas para enviar
	if (windows_midi_raw_multibyte) {
		if (audio_midi_raw_parse_indice-windows_midi_raw_indice==2) {
			enviar=1;
			//printf ("Es multibyte y ha dos mas para enviar\n");
		}
	}

	//Si pasamos de 3 bytes y el actual no es status, es multibyte
	if (!windows_midi_raw_multibyte && (value & 128)==0) {
		if (audio_midi_raw_parse_indice-windows_midi_raw_indice==3) {
			windows_midi_raw_multibyte=1;
			enviar=1;
			//printf ("Son 3 bytes. Activamos multibyte\n");
		}
	}

	//Si hay bit 7 alzado, enviar lo que tengamos pendiente
	if ( (value & 128)) {
		enviar=1;
		windows_midi_raw_multibyte=0;
		//printf ("Es byte de status\n");
	}

	///Enviar si hay al menos 3 bytes por enviar

//z80_byte audio_midi_raw_parse_array[MAX_AUDIO_MIDI_RAW_PARSER_ARRAY];

//Indice al array de bytes recibidos
//int audio_midi_raw_parse_indice=0;
	//printf ("windows midi raw: sending %d bytes of command\n",audio_midi_raw_parse_indice-windows_midi_raw_indice);

	/*
	  debug_printf (VERBOSE_PARANOID,"noteoff event channel %d note %d velocity %d",channel,note,velocity);



  windows_mid_add_note(mensaje);
	*/

	// Si longitud es 4 o menos, enviarlo tal cual
	//if (audio_midi_raw_parse_indice<=4) {
	if (enviar) {
			//primero inicializo todo a 0
  		windows_midi_message mensaje;

  		mensaje.data[0]=0;
  		mensaje.data[1]=0;
  		mensaje.data[2]=0;
  		mensaje.data[3]=0;

		  //Luego meto valores
		  int i;
		  int total=audio_midi_raw_parse_indice-windows_midi_raw_indice;

		  //printf ("Posible enviar total %d bytes a midi\n",total);

		  if (total>0) {
			//printf ("---Enviando total %d bytes a midi\n",total);

			int destino=0;
			for (i=windows_midi_raw_indice;i<windows_midi_raw_indice+total;i++) {
				mensaje.data[destino++]=audio_midi_raw_parse_array[i];
			}

				//Y envio a midi
				windows_mid_add_note(mensaje);

				windows_midi_raw_indice=audio_midi_raw_parse_indice;
		  }
	}

	else {
		//printf ("enviar=0\n");
	}

	/*else {
		//Si son mas , trocear
		//Ejemplo: Received status byte while receiving data. Starting a new command. Previous command lenght: 5
		//Previous message was: [Note on channel 0] Data: [3B 00 40 17 ]
		// noteon con 4 parámetros. Total 5 bytes
		// El señor microsoft dice que se envien en packs de 4 bytes, el segundo pack y siguientes tienen solo 2 bytes, el resto vacios

		//Enviamos primero 3
		windows_midi_message mensaje;

  		mensaje.data[0]=audio_midi_raw_parse_array[0];
  		mensaje.data[1]=audio_midi_raw_parse_array[1];
  		mensaje.data[2]=audio_midi_raw_parse_array[2];
  		mensaje.data[3]=0;

		//Y envio a midi
		windows_mid_add_note(mensaje);

		//Y ahora por cada dos

		int i;
		for (i=3;i<audio_midi_raw_parse_indice;i+=2) {
		  		mensaje.data[0]=audio_midi_raw_parse_array[i];
  				mensaje.data[1]=audio_midi_raw_parse_array[i+1];
  				mensaje.data[2]=0;
  				mensaje.data[3]=0;

				//Y envio a midi
				windows_mid_add_note(mensaje);
		}

	}*/

}

void other_windows_midi_raw(z80_byte value)
{

MIDIHDR buffer;
//LPMIDIHDR buffer;

buffer.lpData=&value;
buffer.dwBufferLength=1;
buffer.dwFlags=0;
midiOutPrepareHeader((HMIDIOUT)lphStream,&buffer,sizeof(MIDIHDR));

midiStreamOut(lphStream,&buffer,sizeof(MIDIHDR));
//printf("Enviando windows_midi raw value %02XH\n",value);

  /*windows_midi_message mensaje;

  mensaje.data[0]=value;
  mensaje.data[1]=0;
  mensaje.data[2]=0;
  mensaje.data[3]=0;


  windows_mid_add_note(mensaje);

  return ;*/

  //midiStreamOut(hms,pmh,1)


}


//Hacer note on de una nota inmediatamente
int windows_note_on(unsigned char channel, unsigned char note,unsigned char velocity)
{

  DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: windows: noteon event channel %d note %d velocity %d",channel,note,velocity);

  windows_midi_message mensaje;

  mensaje.data[0]=0x90;
  mensaje.data[1]=note;
  mensaje.data[2]=velocity;
  mensaje.data[3]=0;


  windows_mid_add_note(mensaje);

  return 0;
}

int windows_note_off(unsigned char channel, unsigned char note,unsigned char velocity)
{

  DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: windows: noteoff event channel %d note %d velocity %d",channel,note,velocity);

  windows_midi_message mensaje;

  mensaje.data[0]=0x80;
  mensaje.data[1]=note;
  mensaje.data[2]=velocity;
  mensaje.data[3]=0;


  windows_mid_add_note(mensaje);


  return 0;
}

int windows_change_instrument(unsigned char instrument)
{

  DBG_PRINT_MIDI_OUT VERBOSE_DEBUG,"MIDI_OUT: windows: change instrument event instrument %d",instrument);

  windows_midi_message mensaje;


    //El mensaje seria 0xC0 + canal

    int i;
    for (i=0;i<16;i++) {

  mensaje.data[0]=0xC0+i;
  mensaje.data[1]=instrument & 127;
  mensaje.data[2]=0;
  mensaje.data[3]=0;


  windows_mid_add_note(mensaje);
    }

  return 0;


}


#endif
//Fin rutinas Midi Windows
