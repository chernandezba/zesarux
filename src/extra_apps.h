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
#ifndef EXTRA_APPS_H
#define EXTRA_APPS_H

#include <stddef.h>

#define EXTRA_APPS_STACK_SIZE 256
#define EXTRA_APPS_TOKEN_SIZE 256
#define EXTRA_APPS_APP_NAME_SIZE 128
#define EXTRA_APPS_VARIABLE_CELLS 512
#define EXTRA_APPS_BINARY_FORMAT_VERSION 1
#define EXTRA_APPS_PARSER_VERSION 1
#define EXTRA_APPS_HISTOGRAM_TOP_COLORS 16
/* Índice reservado para pintar con el color de fondo actual de la ventana. */
#define EXTRA_APPS_PALETTE_WINDOW_BACKGROUND 65535

typedef struct extra_apps_forth extra_apps_forth;

/* Interfaz con el anfitrión: añadir futuras integraciones mediante callbacks
   para que el intérprete Forth siga siendo independiente de ZEsarUX. */
typedef void (*extra_apps_draw_char)(void *window, int x, int y, int character);
typedef void (*extra_apps_draw_pixel)(void *window, int x, int y, int color);
typedef void (*extra_apps_play_tone)(int frequency, int duration);
typedef int (*extra_apps_tone_active)(void);
typedef int (*extra_apps_read_key)(void *window);
/* Consultas del anfitrión; los valores negativos indican que no hay dato.
   INPUT_ROW devuelve los cinco bits pulsados de una fila Spectrum (0..7)
   o del joystick en la fila 8. MEMORY_BYTE lee la memoria mapeada. */
enum { EXTRA_APPS_SCREEN_REALVIDEO=0, EXTRA_APPS_SCREEN_MOUSE_X=1,
       EXTRA_APPS_SCREEN_MOUSE_Y=2, EXTRA_APPS_SCREEN_PIXEL=3,
       EXTRA_APPS_SCREEN_RGB=4, EXTRA_APPS_SCREEN_HISTOGRAM=5,
       EXTRA_APPS_SCREEN_HISTOGRAM_RGB=6, EXTRA_APPS_SCREEN_HISTOGRAM_COUNT=7,
       EXTRA_APPS_SCREEN_HISTOGRAM_PALETTE=8, EXTRA_APPS_SCREEN_HISTOGRAM_OTHER=9,
       EXTRA_APPS_MEMORY_BYTE=10, EXTRA_APPS_INPUT_ROW=11, EXTRA_APPS_AY_VOLUME=12,
       EXTRA_APPS_STYLE_WAVEFORM_COLOR=13 };
typedef long (*extra_apps_screen_query)(int query, int x, int y);
typedef void (*extra_apps_draw_palette_rect)(void *window,int x,int y,int width,int height,int color);
typedef void (*extra_apps_draw_palette_line)(void *window,int x1,int y1,int x2,int y2,int color);

/* Devuelve NULL si el archivo no se puede cargar o tokenizar. */
extern extra_apps_forth *extra_apps_forth_load(const char *path);
/* Formato binario versionado para distribuir aplicaciones compiladas. */
extern extra_apps_forth *extra_apps_forth_load_binary(const char *path);
/* Nombre público definido por APP-NAME dentro de la aplicación. */
extern const char *extra_apps_forth_name(const extra_apps_forth *forth);
/* Título visible definido por APP-TITLE dentro de la aplicación. */
extern const char *extra_apps_forth_title(const extra_apps_forth *forth);
/* Devuelve el tamaño de ventana solicitado por la aplicación. */
extern void extra_apps_forth_window_size(const extra_apps_forth *forth,int *width,int *height);
/* Altura total del contenido; cero utiliza la altura visible. */
extern int extra_apps_forth_window_total_height(const extra_apps_forth *forth);
extern unsigned int extra_apps_binary_required_parser_version(const char *path);
extern int extra_apps_forth_save_binary(const extra_apps_forth *forth, const char *path);
extern int extra_apps_forth_save_binary_min_version(const extra_apps_forth *forth,
                                              const char *path, unsigned int min_parser_version);
/* Devuelve 0 si termina correctamente y -1 ante un error. */
extern int extra_apps_forth_run(extra_apps_forth *forth);
/* Ejecuta una palabra de entrada, si existe, con su ventana y tecla actuales. */
extern int extra_apps_forth_call(extra_apps_forth *forth, const char *word, void *window,
                          int key, extra_apps_draw_char draw_char,
                          extra_apps_draw_pixel draw_pixel);
extern int extra_apps_forth_has_word(extra_apps_forth *forth, const char *word);
/* Indica si la app pidió esperar la liberación completa de cada tecla. */
extern int extra_apps_forth_key_no_repeat(const extra_apps_forth *forth);
/* Asocia el generador de tonos del anfitrión a esta aplicación. */
extern void extra_apps_forth_set_tone_callback(extra_apps_forth *forth, extra_apps_play_tone callback);
/* Consulta si el anfitrión todavía está reproduciendo un tono. */
extern void extra_apps_forth_set_tone_active_callback(extra_apps_forth *forth, extra_apps_tone_active callback);
/* Consulta la tecla actualmente pulsada sin esperar a que se libere. */
extern void extra_apps_forth_set_key_callback(extra_apps_forth *forth, extra_apps_read_key callback);
extern void extra_apps_forth_set_screen_query_callback(extra_apps_forth *forth, extra_apps_screen_query callback);
extern void extra_apps_forth_set_palette_rect_callback(extra_apps_forth *forth, extra_apps_draw_palette_rect callback);
extern void extra_apps_forth_set_palette_line_callback(extra_apps_forth *forth, extra_apps_draw_palette_line callback);
extern const char *extra_apps_forth_error(const extra_apps_forth *forth);
extern void extra_apps_forth_free(extra_apps_forth *forth);

#endif
