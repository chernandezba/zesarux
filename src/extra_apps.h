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

typedef struct extra_apps_forth extra_apps_forth;

/* El anfitrión dibuja en la ventana asociada a esta instancia. */
typedef void (*extra_apps_draw_char)(void *window, int x, int y, int character);
typedef void (*extra_apps_draw_pixel)(void *window, int x, int y, int color);

/* Devuelve NULL si el archivo no se puede cargar o tokenizar. */
extra_apps_forth *extra_apps_forth_load(const char *path);
/* Devuelve 0 si termina correctamente y -1 ante un error. */
int extra_apps_forth_run(extra_apps_forth *forth);
/* Ejecuta una palabra de entrada, si existe, con su ventana y tecla actuales. */
int extra_apps_forth_call(extra_apps_forth *forth, const char *word, void *window,
                          int key, extra_apps_draw_char draw_char,
                          extra_apps_draw_pixel draw_pixel);
int extra_apps_forth_has_word(extra_apps_forth *forth, const char *word);
const char *extra_apps_forth_error(const extra_apps_forth *forth);
void extra_apps_forth_free(extra_apps_forth *forth);

#endif
