/*
    ZEsarUX  ZX Second-Emulator And Released for UniX
    Floppy disk interfaces: Kempston Disc Interface (A1, A6), MGT +D and DISCiPLE, Opus Discovery.
    License: GPLv3 or later
*/

#ifndef FDIF_H
#define FDIF_H

#include "cpu.h"

#define FDIF_TOTAL_DRIVES 4

enum fdif_board_id { FDIF_KDI_A1, FDIF_KDI_A6, FDIF_PLUSD, FDIF_DISCIPLE, FDIF_OPUS, FDIF_TOTAL_BOARDS };

struct s_fdif_board {
    const char *id;          //para la linea de comandos
    const char *name;
    const char *page_name;   //para el depurador
    const char *rom_file;
    int drives;
    int step_ms[4];          //WD1770: 6, 12, 20, 30. WD1772: 6, 12, 2, 3
    int settle_ms;
    int interrupt_starts_motor;    //WD1772: Force Interrupt por si solo enciende el motor
};

extern const struct s_fdif_board fdif_boards[FDIF_TOTAL_BOARDS];
extern z80_bit fdif_enabled;
extern z80_bit fdif_active;
extern int fdif_board;
extern char fdif_rom_file_name[];
extern unsigned int fdif_lost_data_counter;

extern void fdif_enable(void);
extern void fdif_disable(void);
extern void fdif_restore_functions(void);
extern void fdif_reset(void);
extern int fdif_find_board(char *id);
extern void fdif_set_board(int board);

extern int fdif_in_port(z80_byte puerto_l,z80_byte *value);
extern void fdif_out_port(z80_byte puerto_l,z80_byte value);
extern void fdif_pre_opcode_fetch(void);
extern void fdif_post_opcode_fetch(void);
extern void fdif_press_snapshot_button(void);

extern int fdif_insert(int drive,char *file_name);
extern void fdif_eject(int drive);
extern void fdif_flush_contents_to_disk(void);
extern char *fdif_get_file_name(int drive);
extern int fdif_get_write_protect(int drive);
extern void fdif_set_write_protect(int drive,int value);
extern void fdif_get_status(char *buffer);

#endif
