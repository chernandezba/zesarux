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

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "extra_apps.h"

#define FORTH_MAX_SOURCE (1024 * 1024)
#define FORTH_MAX_TOKENS 65536
#define FORTH_MAX_STEPS 1000000
/* El dibujo recursivo del tablero y de los sprites puede acumular varias capas. */
#define FORTH_MAX_DEPTH 128

/* Estos números forman parte del formato v1: no renumerar ni reutilizar códigos. */
typedef enum {
    OP_NOP=0, OP_SKIP_DEFINITION=1, OP_LITERAL=2, OP_STRING=3,
    OP_STRING_REF=4, OP_CALL=5, OP_RETURN=6, OP_JUMP_ZERO=7, OP_JUMP=8,
    OP_PRINT=9, OP_EMIT=10, OP_CR=11, OP_DUP=12, OP_DROP=13,
    OP_SWAP=14, OP_OVER=15, OP_ADD=16, OP_SUB=17, OP_MUL=18,
    OP_DIV=19, OP_MOD=20, OP_EQUAL=21, OP_LESS=22, OP_GREATER=23,
    OP_ZERO_EQUAL=24, OP_VARIABLE=25, OP_ADDRESS=26, OP_FETCH=27,
    OP_STORE=28, OP_KEY=29, OP_FRAME=30, OP_CHAR=31, OP_PIXEL=32,
    OP_TEXT=33, OP_RANDOM=34, OP_LINE=35, OP_RECT=36, OP_TONE=37,
    OP_STRING_CHAR=38, OP_TONE_ACTIVE=39, OP_KEY_HELD=40,
    OP_KEY_NO_REPEAT=41, OP_REALVIDEO=42, OP_MOUSE_X=43,
    OP_MOUSE_Y=44, OP_SCREEN_PIXEL=45, OP_SCREEN_RGB=46,
    OP_WINDOW_PALETTE_RECT=47, OP_SCREEN_HISTOGRAM=48,
    OP_SCREEN_HISTOGRAM_RGB=49, OP_SCREEN_HISTOGRAM_COUNT=50,
    OP_SCREEN_HISTOGRAM_PALETTE=51, OP_SCREEN_HISTOGRAM_OTHER=52,
    OP_MEMORY_BYTE=53, OP_INPUT_ROW=54, OP_AY_VOLUME=55,
    OP_WINDOW_PALETTE_LINE=56, OP_STYLE_WAVEFORM_COLOR=57,
    OP_COUNT=58
} forth_opcode;

/* El texto se conserva para los literales de cadena y los diagnósticos. */
typedef struct {
    char text[EXTRA_APPS_TOKEN_SIZE];
    int line;
    forth_opcode opcode;
    long operand;
    unsigned char skip;
} forth_token;

/* Cada aplicación mantiene sus tokens, su pila y su último error. */
struct extra_apps_forth {
    forth_token *tokens;
    size_t count;
    char app_name[EXTRA_APPS_APP_NAME_SIZE];
    char app_title[EXTRA_APPS_APP_NAME_SIZE];
    int window_width;
    int window_height;
    int window_total_height;
    long stack[EXTRA_APPS_STACK_SIZE];
    int sp;
    char error[256];
    long variables[EXTRA_APPS_VARIABLE_CELLS];
    int variable_count;
    void *window;
    int key;
    int key_no_repeat;
    unsigned long frame;
    unsigned long random_state;
    /* Mantener el intérprete independiente de ZEsarUX: toda nueva función del
       anfitrión debe conectarse mediante callbacks, nunca con llamadas directas
       desde este archivo. Así el conversor también puede usar este núcleo. */
    extra_apps_draw_char draw_char;
    extra_apps_draw_pixel draw_pixel;
    extra_apps_play_tone play_tone;
    extra_apps_tone_active tone_active;
    extra_apps_read_key read_key;
    extra_apps_screen_query screen_query;
    extra_apps_draw_palette_rect draw_palette_rect;
    extra_apps_draw_palette_line draw_palette_line;
    int binary_loaded;
    int entry[4];
};

/* Tabla de nombres usada solo durante la compilación del archivo. */
static const struct { const char *name; forth_opcode opcode; } forth_primitives[] = {
    {".", OP_PRINT}, {"EMIT", OP_EMIT}, {"CR", OP_CR},
    {"DUP", OP_DUP}, {"DROP", OP_DROP}, {"SWAP", OP_SWAP}, {"OVER", OP_OVER},
    {"+", OP_ADD}, {"-", OP_SUB}, {"*", OP_MUL}, {"/", OP_DIV},
    {"MOD", OP_MOD}, {"=", OP_EQUAL}, {"<", OP_LESS}, {">", OP_GREATER}, {"0=", OP_ZERO_EQUAL},
    {"@", OP_FETCH}, {"!", OP_STORE}, {"KEY", OP_KEY}, {"KEY-HELD", OP_KEY_HELD},
    {"KEY-NO-REPEAT", OP_KEY_NO_REPEAT}, {"FRAME", OP_FRAME},
    {"WINDOW-CHAR", OP_CHAR}, {"WINDOW-PIXEL", OP_PIXEL}, {"WINDOW-TEXT", OP_TEXT},
    {"WINDOW-LINE", OP_LINE}, {"WINDOW-RECT", OP_RECT},
    {"RANDOM", OP_RANDOM}, {"TONE", OP_TONE}, {"TONE-ACTIVE", OP_TONE_ACTIVE},
    {"STRING-CHAR", OP_STRING_CHAR},
    {"REALVIDEO", OP_REALVIDEO}, {"MOUSE-X", OP_MOUSE_X},
    {"MOUSE-Y", OP_MOUSE_Y}, {"SCREEN-PIXEL", OP_SCREEN_PIXEL},
    {"SCREEN-RGB", OP_SCREEN_RGB},
    {"WINDOW-PALETTE-RECT", OP_WINDOW_PALETTE_RECT},
    {"SCREEN-HISTOGRAM", OP_SCREEN_HISTOGRAM},
    {"SCREEN-HISTOGRAM-RGB", OP_SCREEN_HISTOGRAM_RGB},
    {"SCREEN-HISTOGRAM-COUNT", OP_SCREEN_HISTOGRAM_COUNT},
    {"SCREEN-HISTOGRAM-PALETTE", OP_SCREEN_HISTOGRAM_PALETTE},
    {"SCREEN-HISTOGRAM-OTHER", OP_SCREEN_HISTOGRAM_OTHER},
    {"MEMORY-BYTE", OP_MEMORY_BYTE}, {"INPUT-ROW", OP_INPUT_ROW},
    {"AY-VOLUME", OP_AY_VOLUME},
    {"WINDOW-PALETTE-LINE", OP_WINDOW_PALETTE_LINE},
    {"STYLE-WAVEFORM-COLOR", OP_STYLE_WAVEFORM_COLOR}
};

/* Registra un error con la línea del token que lo produjo. */
static int forth_error(extra_apps_forth *f, size_t at, const char *format, ...)
{
    va_list args;
    int line = at < f->count ? f->tokens[at].line : 0;

    snprintf(f->error, sizeof(f->error), "linea %d: ", line);
    va_start(args, format);
    vsnprintf(f->error + strlen(f->error), sizeof(f->error) - strlen(f->error), format, args);
    va_end(args);

    return -1;
}

/* Apila un valor y detecta el desbordamiento de la pila de datos. */
static int forth_push(extra_apps_forth *f, size_t at, long value)
{
    if (f->sp == EXTRA_APPS_STACK_SIZE) return forth_error(f, at, "pila llena");

    f->stack[f->sp++] = value;
    return 0;
}

/* Comprueba que una operación dispone de suficientes valores. */
static int forth_need(extra_apps_forth *f, size_t at, int count)
{
    if (f->sp < count) return forth_error(f, at, "pila vacia");
    return 0;
}

static int forth_compile(extra_apps_forth *f);

/* Lee un archivo Forth, separa sus palabras y las compila a instrucciones. */
extra_apps_forth *extra_apps_forth_load(const char *path)
{
    FILE *file;
    long length;
    char *source;
    size_t i, n;
    int line = 1;
    extra_apps_forth *f;

    /* Abrir el archivo y limitar su tamaño antes de reservar memoria. */
    if (!path || !(file = fopen(path, "rb"))) return NULL;
    if (fseek(file, 0, SEEK_END) || (length = ftell(file)) < 0 || length > FORTH_MAX_SOURCE || fseek(file, 0, SEEK_SET)) {
        fclose(file);
        return NULL;
    }

    /* Cargar el contenido completo para recorrerlo una sola vez. */
    source = malloc((size_t)length + 1);
    f = calloc(1, sizeof(*f));
    if (!source || !f) { free(source); free(f); fclose(file); return NULL; }

    /* Cada aplicación recibe su propia secuencia pseudoaleatoria. */
    f->random_state = (unsigned long)time(NULL) ^ (unsigned long)(uintptr_t)f;
    if (fread(source, 1, (size_t)length, file) != (size_t)length) {
        free(source); free(f); fclose(file); return NULL;
    }
    fclose(file);
    source[length] = 0;

    /* Reservar espacio proporcional al archivo y acotado por el máximo de tokens. */
    f->tokens = calloc((size_t)length + 1 < FORTH_MAX_TOKENS ? (size_t)length + 1 : FORTH_MAX_TOKENS,
                       sizeof(*f->tokens));
    if (!f->tokens) { free(source); free(f); return NULL; }

    /* Omitir espacios y comentarios, y convertir cada palabra en un token. */
    for (i = 0; i < (size_t)length;) {
        if (isspace((unsigned char)source[i])) { if (source[i++] == '\n') line++; continue; }
        if (source[i] == '\\') { while (i < (size_t)length && source[i] != '\n') i++; continue; }
        if (source[i] == '(') {
            i++;
            while (i < (size_t)length && source[i] != ')') { if (source[i++] == '\n') line++; }
            if (i < (size_t)length) i++;
            continue;
        }
        if (f->count == FORTH_MAX_TOKENS) goto invalid;
        f->tokens[f->count].line = line;
        n = 0;
        /* Mantener el contenido de ." como una única cadena literal. */
        if ((source[i] == '.' || toupper((unsigned char)source[i]) == 'S') &&
            i + 1 < (size_t)length && source[i + 1] == '"') {
            f->tokens[f->count].text[n++] = (char)toupper((unsigned char)source[i]);
            f->tokens[f->count].text[n++] = '"';
            i += 2;
            while (i < (size_t)length && source[i] != '"') {
                if (n == EXTRA_APPS_TOKEN_SIZE - 1) goto invalid;
                if (source[i] == '\n') line++;
                f->tokens[f->count].text[n++] = source[i++];
            }
            if (i == (size_t)length) goto invalid;
            i++;
        } else {
            while (i < (size_t)length && !isspace((unsigned char)source[i])) {
                if (n == EXTRA_APPS_TOKEN_SIZE - 1) goto invalid;
                f->tokens[f->count].text[n++] = (char)toupper((unsigned char)source[i++]);
            }
        }
        f->tokens[f->count++].text[n] = 0;
    }

    /* Resolver las palabras antes de que la aplicación se ejecute. */
    free(source);
    forth_compile(f);
    return f;

invalid:
    /* Liberar todo si el archivo supera los límites del tokenizador. */
    free(source);
    extra_apps_forth_free(f);
    return NULL;
}

/* Busca la dirección de una palabra definida con dos puntos. */
static int forth_find(extra_apps_forth *f, const char *name)
{
    size_t i;

    /* Los binarios solo conservan las entradas públicas; las llamadas internas ya están resueltas. */
    if (f->binary_loaded) {
        if (!strcmp(name,"INIT")) return f->entry[0];
        if (!strcmp(name,"ON-KEY")) return f->entry[1];
        if (!strcmp(name,"ON-OVERLAY")) return f->entry[2];
        if (!strcmp(name,"ON-PIXEL-REDRAW")) return f->entry[3];
        return -1;
    }

    for (i = 0; i + 1 < f->count; i++)
        if (!strcmp(f->tokens[i].text, ":") && !strcmp(f->tokens[i + 1].text, name)) return (int)i + 2;
    return -1;
}

/* Localiza una variable declarada anteriormente. */
static int forth_find_variable(extra_apps_forth *f, const char *name)
{
    size_t i;

    for (i = 0; i + 1 < f->count; i++) {
        if (f->tokens[i].opcode == OP_VARIABLE && !strcmp(f->tokens[i + 1].text, name))
            return (int)f->tokens[i].operand;
    }

    return -1;
}

/* La compilación resuelve nombres y saltos una sola vez. */
static int forth_compile(extra_apps_forth *f)
{
    size_t i, j, definition_start = 0, controls[FORTH_MAX_DEPTH], top = 0;
    int in_definition = 0;

    /* Traducir palabras estructurales a saltos y direcciones de retorno. */
    for (i = 0; i < f->count; i++) {
        forth_token *t = &f->tokens[i];
        char *tail;
        long number;
        int target;

        /* Extraer el identificador de geometría una sola vez, fuera de las definiciones. */
        if (!strcmp(t->text, "APP-NAME")) {
            const char *value;
            size_t length;

            if (in_definition || f->app_name[0] || i + 1 == f->count)
                return forth_error(f, i, "APP-NAME invalido");

            value=f->tokens[i+1].text;
            if (value[0]!='S' || value[1]!='"')
                return forth_error(f, i, "APP-NAME necesita una cadena S\"");

            length=strlen(value+2);
            if (!length || length>=sizeof(f->app_name))
                return forth_error(f, i, "longitud de APP-NAME invalida");

            /* La clave estable solo admite letras ASCII minúsculas. */
            for (j=0;j<length;j++)
                if (value[j+2]<'a' || value[j+2]>'z')
                    return forth_error(f,i,"APP-NAME solo admite letras a-z");

            memcpy(f->app_name,value+2,length+1);
            t->opcode=OP_NOP;
            f->tokens[++i].opcode=OP_NOP;
            continue;
        }

        /* Guardar el título visible sin generar instrucciones ejecutables. */
        if (!strcmp(t->text,"APP-TITLE")) {
            const char *value;
            size_t length;

            if (in_definition || f->app_title[0] || i+1==f->count)
                return forth_error(f,i,"APP-TITLE invalido");

            value=f->tokens[i+1].text;
            if (value[0]!='S' || value[1]!='"')
                return forth_error(f,i,"APP-TITLE necesita una cadena S\"");

            length=strlen(value+2);
            if (!length || length>=sizeof(f->app_title))
                return forth_error(f,i,"longitud de APP-TITLE invalida");

            memcpy(f->app_title,value+2,length+1);
            t->opcode=OP_NOP;
            f->tokens[++i].opcode=OP_NOP;
            continue;
        }

        /* Guardar la geometría solicitada sin generar instrucciones ejecutables. */
        if (!strcmp(t->text, "APP-SIZE")) {
            char *end;
            long width,height;

            if (in_definition || f->window_width || i+2>=f->count)
                return forth_error(f,i,"APP-SIZE invalido");
            errno=0;
            width=strtol(f->tokens[i+1].text,&end,10);
            if (errno || *end || width<8 || width>80)
                return forth_error(f,i,"ancho de APP-SIZE invalido");
            errno=0;
            height=strtol(f->tokens[i+2].text,&end,10);
            if (errno || *end || height<8 || height>80)
                return forth_error(f,i,"alto de APP-SIZE invalido");
            f->window_width=(int)width;
            f->window_height=(int)height;
            t->opcode=OP_NOP;
            f->tokens[++i].opcode=OP_NOP;
            f->tokens[++i].opcode=OP_NOP;
            continue;
        }

        /* La altura del contenido puede superar la altura visible de la ventana. */
        if (!strcmp(t->text, "APP-TOTAL-HEIGHT")) {
            char *end;
            long height;

            if (in_definition || f->window_total_height || i+1>=f->count)
                return forth_error(f,i,"APP-TOTAL-HEIGHT invalido");
            errno=0;
            height=strtol(f->tokens[i+1].text,&end,10);
            if (errno || *end || height<8 || height>1024)
                return forth_error(f,i,"altura de APP-TOTAL-HEIGHT invalida");
            f->window_total_height=(int)height;
            t->opcode=OP_NOP;
            f->tokens[++i].opcode=OP_NOP;
            continue;
        }

        if (!strcmp(t->text, "VARIABLE") || !strcmp(t->text, "ARRAY")) {
            int cells = 1;

            if (!strcmp(t->text, "ARRAY")) {
                char *end;
                long requested_cells;

                if (i + 2 >= f->count) return forth_error(f, i, "falta longitud de ARRAY");

                errno = 0;
                requested_cells = strtol(f->tokens[i + 2].text, &end, 10);
                if (*end || errno == ERANGE || requested_cells < 1 ||
                    requested_cells > EXTRA_APPS_VARIABLE_CELLS)
                    return forth_error(f, i, "longitud de ARRAY invalida");

                cells = (int)requested_cells;
            }

            if (in_definition || i + 1 == f->count ||
                cells > EXTRA_APPS_VARIABLE_CELLS - f->variable_count)
                return forth_error(f, i, "declaracion de variable invalida");

            t->opcode = OP_VARIABLE;
            t->operand = f->variable_count;
            t->skip = !strcmp(t->text,"ARRAY") ? 2 : 1;
            f->variable_count += cells;
            f->tokens[++i].opcode = OP_NOP;
            if (t->skip==2) f->tokens[++i].opcode = OP_NOP;
            continue;
        }

        if (!strcmp(t->text, ":")) {
            if (in_definition || i + 1 == f->count || !strcmp(f->tokens[i + 1].text, ";"))
                return forth_error(f, i, "definicion invalida");
            t->opcode = OP_SKIP_DEFINITION;
            definition_start = i;
            f->tokens[++i].opcode = OP_NOP;
            in_definition = 1;
            continue;
        }
        if (!strcmp(t->text, ";")) {
            if (!in_definition || top) return forth_error(f, i, "fin de definicion inesperado");
            t->opcode = OP_RETURN;
            f->tokens[definition_start].operand = (long)i;
            in_definition = 0;
            continue;
        }
        if (!strcmp(t->text, "IF")) {
            if (!in_definition || top == FORTH_MAX_DEPTH) return forth_error(f, i, "IF invalido");
            t->opcode = OP_JUMP_ZERO;
            controls[top++] = i;
            continue;
        }
        if (!strcmp(t->text, "ELSE")) {
            if (!top || f->tokens[controls[top - 1]].opcode != OP_JUMP_ZERO)
                return forth_error(f, i, "ELSE sin IF");
            f->tokens[controls[--top]].operand = (long)i + 1;
            t->opcode = OP_JUMP;
            controls[top++] = i;
            continue;
        }
        if (!strcmp(t->text, "THEN")) {
            if (!top) return forth_error(f, i, "THEN sin IF");
            f->tokens[controls[--top]].operand = (long)i + 1;
            t->opcode = OP_NOP;
            continue;
        }

        /* Resolver una primitiva, un número o una llamada a otra palabra. */
        if (!strcmp(t->text, "EXIT")) { t->opcode = OP_RETURN; continue; }
        if (t->text[0] == '.' && t->text[1] == '"') { t->opcode = OP_STRING; continue; }
        if (t->text[0] == 'S' && t->text[1] == '"') { t->opcode = OP_STRING_REF; continue; }
        for (j = 0; j < sizeof(forth_primitives) / sizeof(forth_primitives[0]); j++)
            if (!strcmp(t->text, forth_primitives[j].name)) break;
        if (j < sizeof(forth_primitives) / sizeof(forth_primitives[0])) {
            t->opcode = forth_primitives[j].opcode;
            continue;
        }
        errno = 0;
        number = strtol(t->text, &tail, 0);
        if (tail != t->text && !*tail && errno != ERANGE) {
            t->opcode = OP_LITERAL;
            t->operand = number;
            continue;
        }
        target = forth_find(f, t->text);
        if (target >= 0) {
            t->opcode = OP_CALL;
            t->operand = target;
            continue;
        }

        target = forth_find_variable(f, t->text);
        if (target >= 0) {
            t->opcode = OP_ADDRESS;
            t->operand = target;
            continue;
        }
        return forth_error(f, i, "palabra desconocida: %s", t->text);
    }

    if (in_definition) return forth_error(f, f->count - 1, "definicion incompleta");
    if (!f->app_name[0] || !f->app_title[0])
        return forth_error(f,f->count ? f->count-1 : 0,"faltan APP-NAME o APP-TITLE");
    return 0;
}

/*
   Formato .zesaruxapp v1, siempre en little endian:
   12 bytes de firma "ZESARUXAPP01", u16 versión de formato, u16 intérprete mínimo,
   u32 número de instrucciones, u16 celdas, u16 altura total opcional y
   cuatro u32 de entradas. Una altura total de cero usa la altura visible.
   Sigue u8 longitud del identificador y sus bytes ofuscados, u8 longitud del
   título y sus bytes ofuscados, y dos u16 con las dimensiones de ventana.
   Cada instrucción guarda u8 opcode, u8 longitud de declaración, u16 longitud
   de texto y u64 operando. El texto sigue al registro con cada byte ofuscado
   mediante XOR con (A5H XOR posición*17). Los opcodes de este archivo no se
   renumeran nunca; una semántica incompatible requiere una nueva versión.
*/
static const unsigned char forth_binary_magic[12]={
    'Z','E','S','A','R','U','X','A','P','P','0','1'
};

/* Escribe un entero en un número fijo de bytes, independiente de la máquina. */
static int forth_write_number(FILE *file,uint64_t value,int bytes)
{
    int i;

    for (i=0;i<bytes;i++) {
        if (fputc((int)(value & 255U),file)==EOF) return -1;
        value>>=8;
    }

    return 0;
}

/* Lee un entero little endian y detecta archivos truncados. */
static int forth_read_number(FILE *file,uint64_t *value,int bytes)
{
    int i,c;

    *value=0;
    for (i=0;i<bytes;i++) {
        c=fgetc(file);
        if (c==EOF) return -1;
        *value|=(uint64_t)(unsigned char)c << (i*8);
    }

    return 0;
}

/* Consulta la versión mínima sin ejecutar el archivo; cero indica cabecera inválida. */
unsigned int extra_apps_binary_required_parser_version(const char *path)
{
    FILE *file;
    unsigned char magic[sizeof(forth_binary_magic)];
    uint64_t format_version,min_parser_version;

    if (!path || !(file=fopen(path,"rb"))) return 0;

    if (fread(magic,1,sizeof(magic),file)!=sizeof(magic) ||
        memcmp(magic,forth_binary_magic,sizeof(magic)) ||
        forth_read_number(file,&format_version,2) ||
        forth_read_number(file,&min_parser_version,2) ||
        format_version!=EXTRA_APPS_BINARY_FORMAT_VERSION ||
        min_parser_version<1 || min_parser_version>UINT_MAX) {
        fclose(file);
        return 0;
    }

    fclose(file);
    return (unsigned int)min_parser_version;
}

/* Crea un binario con la versión mínima solicitada del intérprete. */
int extra_apps_forth_save_binary_min_version(const extra_apps_forth *f,
                                              const char *path,unsigned int min_parser_version)
{
    static const char *entries[4]={"INIT","ON-KEY","ON-OVERLAY","ON-PIXEL-REDRAW"};
    FILE *file;
    char *temporary_path;
    size_t i,j,length;
    int target,result=0;

    if (!f || !path || f->error[0] || !f->app_name[0] || !f->app_title[0] || !f->window_width ||
        (f->window_total_height && f->window_total_height<f->window_height) || min_parser_version<1 ||
        min_parser_version>EXTRA_APPS_PARSER_VERSION) return -1;

    temporary_path=malloc(strlen(path)+5);
    if (!temporary_path) return -1;
    sprintf(temporary_path,"%s.tmp",path);

    file=fopen(temporary_path,"wb");
    if (!file) { free(temporary_path); return -1; }

    /* La cabecera fija permite rechazar formatos o intérpretes incompatibles. */
    if (fwrite(forth_binary_magic,1,sizeof(forth_binary_magic),file)!=sizeof(forth_binary_magic) ||
        forth_write_number(file,EXTRA_APPS_BINARY_FORMAT_VERSION,2) ||
        forth_write_number(file,min_parser_version,2) ||
        forth_write_number(file,f->count,4) ||
        forth_write_number(file,(unsigned int)f->variable_count,2) ||
        forth_write_number(file,f->window_total_height,2)) result=-1;

    for (i=0;i<4 && !result;i++) {
        target=forth_find((extra_apps_forth *)f,entries[i]);
        if (forth_write_number(file,target<0 ? UINT32_MAX : (uint32_t)target,4)) result=-1;
    }

    /* Guardar el nombre dentro del archivo para no depender de su ruta. */
    length=strlen(f->app_name);
    if (!result && forth_write_number(file,length,1)) result=-1;
    for (j=0;j<length && !result;j++) {
        unsigned char encoded=(unsigned char)f->app_name[j] ^
            (unsigned char)(0xA5U ^ (unsigned int)(j*17U));
        if (fputc(encoded,file)==EOF) result=-1;
    }

    /* Guardar el título por separado para que el archivo se pueda renombrar. */
    length=strlen(f->app_title);
    if (!result && forth_write_number(file,length,1)) result=-1;
    for (j=0;j<length && !result;j++) {
        unsigned char encoded=(unsigned char)f->app_title[j] ^
            (unsigned char)(0xA5U ^ (unsigned int)(j*17U));
        if (fputc(encoded,file)==EOF) result=-1;
    }

    /* El tamaño acompaña al nombre en la cabecera de todas las apps nuevas. */
    if (!result && (forth_write_number(file,f->window_width,2) ||
                    forth_write_number(file,f->window_height,2))) result=-1;

    /* Los nombres de palabras se descartan; solo se guardan opcodes y literales. */
    for (i=0;i<f->count && !result;i++) {
        const forth_token *token=&f->tokens[i];
        int is_string=token->opcode==OP_STRING || token->opcode==OP_STRING_REF;

        length=is_string ? strlen(token->text+2) : 0;
        if (length>EXTRA_APPS_TOKEN_SIZE-3 ||
            forth_write_number(file,(unsigned int)token->opcode,1) ||
            forth_write_number(file,token->skip,1) ||
            forth_write_number(file,length,2) ||
            forth_write_number(file,(uint64_t)(int64_t)token->operand,8)) {
            result=-1;
            break;
        }

        for (j=0;j<length;j++) {
            unsigned char encoded=(unsigned char)token->text[j+2] ^
                (unsigned char)(0xA5U ^ (unsigned int)(j*17U));
            if (fputc(encoded,file)==EOF) { result=-1; break; }
        }
    }

    if (fclose(file)!=0) result=-1;
    if (!result && rename(temporary_path,path)!=0) result=-1;
    if (result) remove(temporary_path);
    free(temporary_path);
    return result;
}

/* Usa la versión actual como mínimo cuando no se especifica otra. */
int extra_apps_forth_save_binary(const extra_apps_forth *f,const char *path)
{
    return extra_apps_forth_save_binary_min_version(f,path,EXTRA_APPS_PARSER_VERSION);
}

/* Lee y valida una aplicación compilada antes de que pueda ejecutarse. */
extra_apps_forth *extra_apps_forth_load_binary(const char *path)
{
    FILE *file;
    unsigned char magic[sizeof(forth_binary_magic)];
    uint64_t format_version,min_parser_version,count,cells,reserved,raw,skip,length,operand;
    uint64_t entry[4],name_length,title_length,window_width,window_height;
    extra_apps_forth *f=NULL;
    size_t i,j;

    if (!path || !(file=fopen(path,"rb"))) return NULL;

    /* Validar firma, versiones, tamaños y entradas antes de reservar memoria. */
    if (fread(magic,1,sizeof(magic),file)!=sizeof(magic) ||
        memcmp(magic,forth_binary_magic,sizeof(magic)) ||
        forth_read_number(file,&format_version,2) ||
        forth_read_number(file,&min_parser_version,2) ||
        forth_read_number(file,&count,4) ||
        forth_read_number(file,&cells,2) ||
        forth_read_number(file,&reserved,2) ||
        format_version!=EXTRA_APPS_BINARY_FORMAT_VERSION ||
        min_parser_version<1 || min_parser_version>EXTRA_APPS_PARSER_VERSION ||
        count>FORTH_MAX_TOKENS || cells>EXTRA_APPS_VARIABLE_CELLS ||
        (reserved && (reserved<8 || reserved>1024))) goto invalid;

    for (i=0;i<4;i++) {
        if (forth_read_number(file,&entry[i],4) ||
            (entry[i]!=UINT32_MAX && entry[i]>=count)) goto invalid;
    }

    /* Leer el nombre antes de los tokens y rechazar nombres vacíos o truncados. */
    if (forth_read_number(file,&name_length,1) || !name_length ||
        name_length>=EXTRA_APPS_APP_NAME_SIZE) goto invalid;

    f=calloc(1,sizeof(*f));
    if (!f) goto invalid;

    for (j=0;j<name_length;j++) {
        int c=fgetc(file);
        if (c==EOF) goto invalid;
        f->app_name[j]=(char)((unsigned char)c ^
            (unsigned char)(0xA5U ^ (unsigned int)(j*17U)));
        if (f->app_name[j]<'a' || f->app_name[j]>'z') goto invalid;
    }
    f->app_name[name_length]=0;

    /* Leer y validar el título visible que acompaña al identificador. */
    if (forth_read_number(file,&title_length,1) || !title_length ||
        title_length>=EXTRA_APPS_APP_NAME_SIZE) goto invalid;
    for (j=0;j<title_length;j++) {
        int c=fgetc(file);
        if (c==EOF) goto invalid;
        f->app_title[j]=(char)((unsigned char)c ^
            (unsigned char)(0xA5U ^ (unsigned int)(j*17U)));
        if (!f->app_title[j]) goto invalid;
    }
    f->app_title[title_length]=0;

    /* Validar las dimensiones antes de ofrecerlas al gestor de ventanas. */
    if (forth_read_number(file,&window_width,2) ||
        forth_read_number(file,&window_height,2) ||
        window_width<8 || window_width>80 || window_height<8 || window_height>80) goto invalid;
    f->window_width=(int)window_width;
    f->window_height=(int)window_height;
    if (reserved && reserved<window_height) goto invalid;
    f->window_total_height=(int)reserved;

    f->tokens=calloc(count ? (size_t)count : 1,sizeof(*f->tokens));
    if (!f->tokens) goto invalid;

    f->count=(size_t)count;
    f->variable_count=(int)cells;
    f->random_state=(unsigned long)time(NULL) ^ (unsigned long)(uintptr_t)f;
    for (i=0;i<4;i++) f->entry[i]=entry[i]==UINT32_MAX ? -1 : (int)entry[i];

    /* Decodificar registros y rechazar instrucciones o saltos fuera de rango. */
    for (i=0;i<f->count;i++) {
        forth_token *token=&f->tokens[i];
        int is_string;
        int64_t signed_operand;

        if (forth_read_number(file,&raw,1) || forth_read_number(file,&skip,1) ||
            forth_read_number(file,&length,2) || forth_read_number(file,&operand,8)) goto invalid;

        signed_operand=operand<=INT64_MAX ? (int64_t)operand : -1-(int64_t)(~operand);
        if (raw>=OP_COUNT || signed_operand>LONG_MAX || signed_operand<LONG_MIN) goto invalid;

        token->opcode=(forth_opcode)raw;
        token->skip=(unsigned char)skip;
        token->operand=(long)signed_operand;
        is_string=token->opcode==OP_STRING || token->opcode==OP_STRING_REF;

        if ((!is_string && length!=0) || length>EXTRA_APPS_TOKEN_SIZE-3 ||
            (token->opcode==OP_VARIABLE ? (skip!=1 && skip!=2) : skip!=0)) goto invalid;

        if (is_string) {
            token->text[0]=token->opcode==OP_STRING ? '.' : 'S';
            token->text[1]='"';
            for (j=0;j<length;j++) {
                int c=fgetc(file);
                if (c==EOF) goto invalid;
                token->text[j+2]=(char)((unsigned char)c ^
                    (unsigned char)(0xA5U ^ (unsigned int)(j*17U)));
                if (token->text[j+2]==0) goto invalid;
            }
            token->text[length+2]=0;
        }

        if ((token->opcode==OP_CALL && (token->operand<0 || (size_t)token->operand>=f->count)) ||
            ((token->opcode==OP_JUMP || token->opcode==OP_JUMP_ZERO) &&
             (token->operand<1 || (size_t)token->operand>f->count)) ||
            (token->opcode==OP_SKIP_DEFINITION &&
             (token->operand<0 || (size_t)token->operand>=f->count)) ||
            ((token->opcode==OP_ADDRESS || token->opcode==OP_VARIABLE) &&
             (token->operand<0 || token->operand>=f->variable_count))) goto invalid;
    }

    /* Comprobar la estructura completa para evitar saltos de control inválidos. */
    for (i=0;i<f->count;i++) {
        forth_token *token=&f->tokens[i];

        if (token->opcode==OP_VARIABLE &&
            i+token->skip>=f->count) goto invalid;

        if (token->opcode==OP_SKIP_DEFINITION &&
            ((size_t)token->operand<=i ||
             f->tokens[token->operand].opcode!=OP_RETURN)) goto invalid;
    }

    for (i=0;i<4;i++) {
        int target=f->entry[i];

        if (target>=0 &&
            (target<2 || f->tokens[target-2].opcode!=OP_SKIP_DEFINITION ||
             f->tokens[target-2].operand<target)) goto invalid;
    }

    if (fgetc(file)!=EOF) goto invalid;
    fclose(file);
    f->binary_loaded=1;
    return f;

invalid:
    fclose(file);
    extra_apps_forth_free(f);
    return NULL;
}

/* Dibuja una línea usando el callback de píxeles de la ventana activa. */
static void forth_draw_line(extra_apps_forth *f,int x1,int y1,int x2,int y2,int color)
{
    int dx=abs(x2-x1),dy=-abs(y2-y1);
    int step_x=x1<x2 ? 1 : -1;
    int step_y=y1<y2 ? 1 : -1;
    int error=dx+dy;

    while (f->draw_pixel) {
        int twice;

        f->draw_pixel(f->window,x1,y1,color);
        if (x1==x2 && y1==y2) break;

        twice=2*error;
        if (twice>=dy) { error+=dy; x1+=step_x; }
        if (twice<=dx) { error+=dx; y1+=step_y; }
    }
}

/* Rellena un rectángulo pequeño con píxeles del color indicado. */
static void forth_draw_rect(extra_apps_forth *f,int x,int y,int width,int height,int color)
{
    int row,column;

    if (!f->draw_pixel) return;

    for (row=0;row<height;row++) {
        for (column=0;column<width;column++) {
            f->draw_pixel(f->window,x+column,y+row,color);
        }
    }
}

/* Ejecuta instrucciones compiladas sin buscar ni comparar nombres Forth. */
static int forth_execute(extra_apps_forth *f, size_t start, size_t end, int depth, unsigned long *steps)
{
    size_t pc;

    /* Acotar la recursión para evitar agotar la pila de C. */
    if (depth > FORTH_MAX_DEPTH) return forth_error(f, start, "demasiadas llamadas anidadas");
    for (pc = start; pc < end; pc++) {
        forth_token *t = &f->tokens[pc];
        long a, b, value;
        long args[5];
        int k;

        /* El límite de pasos impide que una app bloquee el emulador. */
        if (++*steps > FORTH_MAX_STEPS) return forth_error(f, pc, "limite de instrucciones excedido");

        /* Despachar directamente el código ya compilado. */
        switch (t->opcode) {
            case OP_NOP: break;
            case OP_SKIP_DEFINITION: return forth_error(f, pc, "definicion ejecutada directamente");
            case OP_VARIABLE: return forth_error(f, pc, "declaracion ejecutada directamente");
            case OP_LITERAL: if (forth_push(f, pc, t->operand)) return -1; break;
            case OP_ADDRESS: if (forth_push(f, pc, t->operand)) return -1; break;
            case OP_STRING: printf("%s", t->text + 2); break;
            case OP_STRING_REF: if (forth_push(f, pc, (long)pc)) return -1; break;
            case OP_CALL:
                if (forth_execute(f, (size_t)t->operand, f->count, depth + 1, steps)) return -1;
                break;
            case OP_RETURN: return 0;
            case OP_JUMP_ZERO:
                if (forth_need(f, pc, 1)) return -1;
                if (!f->stack[--f->sp]) pc = (size_t)t->operand - 1;
                break;
            case OP_JUMP: pc = (size_t)t->operand - 1; break;
            case OP_PRINT: if (forth_need(f, pc, 1)) return -1; printf("%ld ", f->stack[--f->sp]); break;
            case OP_EMIT: if (forth_need(f, pc, 1)) return -1; printf("%c", (unsigned char)f->stack[--f->sp]); break;
            case OP_CR: printf("\n"); break;
            case OP_KEY: if (forth_push(f, pc, f->key)) return -1; break;
            case OP_KEY_HELD:
                /* Consultar el teclado actual mediante el anfitrión, sin bloquear. */
                if (forth_push(f,pc,f->read_key ? f->read_key(f->window) : 0)) return -1;
                break;
            case OP_KEY_NO_REPEAT:
                /* La app solicita una pulsación por cada liberación completa. */
                f->key_no_repeat=1;
                break;
            case OP_FRAME: if (forth_push(f, pc, (long)f->frame)) return -1; break;
            case OP_REALVIDEO:
            case OP_MOUSE_X:
            case OP_MOUSE_Y:
            case OP_STYLE_WAVEFORM_COLOR:
                /* Consultar el vídeo, el ratón o el estilo sin conocer ZEsarUX. */
                a=t->opcode==OP_REALVIDEO ? EXTRA_APPS_SCREEN_REALVIDEO :
                  t->opcode==OP_MOUSE_X ? EXTRA_APPS_SCREEN_MOUSE_X :
                  t->opcode==OP_MOUSE_Y ? EXTRA_APPS_SCREEN_MOUSE_Y : EXTRA_APPS_STYLE_WAVEFORM_COLOR;
                if (forth_push(f,pc,f->screen_query ? f->screen_query((int)a,0,0) :
                    (t->opcode==OP_REALVIDEO ? 0 : -1))) return -1;
                break;
            case OP_SCREEN_PIXEL:
                /* Consumir las coordenadas y devolver el índice de paleta o -1. */
                if (forth_need(f,pc,2)) return -1;
                b=f->stack[--f->sp];
                a=f->stack[f->sp-1];
                f->stack[f->sp-1]=f->screen_query && a>=0 && a<=INT_MAX &&
                    b>=0 && b<=INT_MAX ?
                    f->screen_query(EXTRA_APPS_SCREEN_PIXEL,(int)a,(int)b) : -1;
                break;
            case OP_SCREEN_RGB:
                /* Traducir un índice de paleta a RGB de 24 bits. */
                if (forth_need(f,pc,1)) return -1;
                a=f->stack[f->sp-1];
                f->stack[f->sp-1]=f->screen_query && a>=0 && a<=INT_MAX ?
                    f->screen_query(EXTRA_APPS_SCREEN_RGB,(int)a,0) : -1;
                break;
            case OP_MEMORY_BYTE:
            case OP_INPUT_ROW:
            case OP_AY_VOLUME:
                /* Consultas de memoria, entrada y audio a través del anfitrión. */
                if (forth_need(f,pc,1)) return -1;
                a=f->stack[f->sp-1];
                b=t->opcode==OP_MEMORY_BYTE ? EXTRA_APPS_MEMORY_BYTE :
                  t->opcode==OP_INPUT_ROW ? EXTRA_APPS_INPUT_ROW : EXTRA_APPS_AY_VOLUME;
                f->stack[f->sp-1]=f->screen_query && a>=0 && a<=INT_MAX ?
                    f->screen_query((int)b,(int)a,0) : -1;
                break;
            case OP_SCREEN_HISTOGRAM:
            case OP_SCREEN_HISTOGRAM_OTHER:
                /* Pedir un recuento completo o los píxeles fuera de los colores principales. */
                a=t->opcode==OP_SCREEN_HISTOGRAM ? EXTRA_APPS_SCREEN_HISTOGRAM :
                    EXTRA_APPS_SCREEN_HISTOGRAM_OTHER;
                if (forth_push(f,pc,f->screen_query ? f->screen_query((int)a,0,0) : -1)) return -1;
                break;
            case OP_SCREEN_HISTOGRAM_RGB:
            case OP_SCREEN_HISTOGRAM_COUNT:
            case OP_SCREEN_HISTOGRAM_PALETTE:
                /* Consultar una entrada ordenada del histograma sin acceder al vídeo desde el parser. */
                if (forth_need(f,pc,1)) return -1;
                a=f->stack[f->sp-1];
                b=t->opcode==OP_SCREEN_HISTOGRAM_RGB ? EXTRA_APPS_SCREEN_HISTOGRAM_RGB :
                    t->opcode==OP_SCREEN_HISTOGRAM_COUNT ? EXTRA_APPS_SCREEN_HISTOGRAM_COUNT :
                    EXTRA_APPS_SCREEN_HISTOGRAM_PALETTE;
                f->stack[f->sp-1]=f->screen_query && a>=0 && a<EXTRA_APPS_HISTOGRAM_TOP_COLORS ?
                    f->screen_query((int)b,(int)a,0) : -1;
                break;
            case OP_WINDOW_PALETTE_RECT:
                /* Dibujar una muestra con el índice de paleta original. */
                if (forth_need(f,pc,5)) return -1;
                for (k=4;k>=0;k--) args[k]=f->stack[--f->sp];
                if (args[0]<0 || args[0]>4096 || args[1]<0 || args[1]>4096 ||
                    args[2]<1 || args[3]<1 ||
                    args[2]>256 || args[3]>256 || args[4]<0 || args[4]>65535)
                    return forth_error(f,pc,"muestra de color fuera de rango");
                if (f->draw_palette_rect)
                    f->draw_palette_rect(f->window,(int)args[0],(int)args[1],
                        (int)args[2],(int)args[3],(int)args[4]);
                break;
            case OP_WINDOW_PALETTE_LINE:
                /* Dibujar con un índice de paleta del estilo, sin limitarlo a Spectrum. */
                if (forth_need(f,pc,5)) return -1;
                for (k=4;k>=0;k--) args[k]=f->stack[--f->sp];
                if (args[0]<0 || args[0]>4096 || args[1]<0 || args[1]>4096 ||
                    args[2]<0 || args[2]>4096 || args[3]<0 || args[3]>4096 ||
                    args[4]<0 || args[4]>65535)
                    return forth_error(f,pc,"línea de paleta fuera de rango");
                if (f->draw_palette_line)
                    f->draw_palette_line(f->window,(int)args[0],(int)args[1],
                        (int)args[2],(int)args[3],(int)args[4]);
                break;
            case OP_RANDOM:
                if (forth_need(f, pc, 1)) return -1;

                a = f->stack[f->sp - 1];
                if (a <= 0) return forth_error(f, pc, "limite de RANDOM invalido");

                /* RANDOM sustituye n por un valor entre cero y n menos uno. */
                f->random_state = f->random_state * 1664525UL + 1013904223UL;
                f->stack[f->sp - 1] = (long)((f->random_state >> 8) % (unsigned long)a);
                break;
            case OP_TONE:
                /* Consumir frecuencia y duración; el sonido continúa sin bloquear la app. */
                if (forth_need(f,pc,2)) return -1;
                b=f->stack[--f->sp];
                a=f->stack[--f->sp];
                if (a<1 || a>7800 || b<1 || b>3000)
                    return forth_error(f,pc,"frecuencia o duracion de tono invalida");
                if (f->play_tone) f->play_tone((int)a,(int)b);
                break;
            case OP_TONE_ACTIVE:
                /* Consultar el audio sin acoplar el intérprete al anfitrión. */
                if (forth_push(f,pc,f->tone_active && f->tone_active() ? -1 : 0)) return -1;
                break;
            case OP_STRING_CHAR:
                /* Leer un carácter de una cadena literal sin conocer su texto al ejecutar. */
                if (forth_need(f,pc,2)) return -1;
                b=f->stack[--f->sp];
                a=f->stack[f->sp-1];
                if (a<0 || (size_t)a>=f->count || f->tokens[a].opcode!=OP_STRING_REF ||
                    b<0 || (size_t)b>=strlen(f->tokens[a].text+2))
                    return forth_error(f,pc,"indice de cadena invalido");
                f->stack[f->sp-1]=(unsigned char)f->tokens[a].text[b+2];
                break;
            case OP_FETCH:
                if (forth_need(f, pc, 1)) return -1;
                a = f->stack[f->sp - 1];
                if (a < 0 || a >= f->variable_count) return forth_error(f, pc, "direccion de variable invalida");
                f->stack[f->sp - 1] = f->variables[a];
                break;
            case OP_STORE:
                if (forth_need(f, pc, 2)) return -1;
                a = f->stack[--f->sp];
                b = f->stack[--f->sp];
                if (a < 0 || a >= f->variable_count) return forth_error(f, pc, "direccion de variable invalida");
                f->variables[a] = b;
                break;
            case OP_CHAR:
            case OP_PIXEL:
            case OP_TEXT:
                if (forth_need(f, pc, 3)) return -1;
                value = f->stack[--f->sp];
                b = f->stack[--f->sp];
                a = f->stack[--f->sp];
                if (t->opcode == OP_CHAR && f->draw_char) f->draw_char(f->window, (int)a, (int)b, (int)value);
                if (t->opcode == OP_PIXEL) {
                    if (value<0 || value>15 || a<0 || a>4096 || b<0 || b>4096)
                        return forth_error(f,pc,"pixel o color fuera de rango");
                    if (f->draw_pixel) f->draw_pixel(f->window,(int)a,(int)b,(int)value);
                }
                if (t->opcode == OP_TEXT) {
                    const char *string;
                    int x = (int)a;

                    if (value < 0 || (size_t)value >= f->count || f->tokens[value].opcode != OP_STRING_REF)
                        return forth_error(f, pc, "cadena de ventana invalida");

                    string = f->tokens[value].text + 2;
                    while (*string && f->draw_char) f->draw_char(f->window, x++, (int)b, (unsigned char)*string++);
                }
                break;
            case OP_LINE:
            case OP_RECT:
                if (forth_need(f,pc,5)) return -1;

                for (k=4;k>=0;k--) args[k]=f->stack[--f->sp];
                if (args[4]<0 || args[4]>15 || args[0]<0 || args[0]>4096 ||
                    args[1]<0 || args[1]>4096 || args[2]<0 || args[2]>4096 ||
                    args[3]<0 || args[3]>4096)
                    return forth_error(f,pc,"píxel o color fuera de rango");

                if (t->opcode==OP_LINE) {
                    forth_draw_line(f,(int)args[0],(int)args[1],(int)args[2],(int)args[3],(int)args[4]);
                } else {
                    if (args[2]<1 || args[2]>256 || args[3]<1 || args[3]>256)
                        return forth_error(f,pc,"rectángulo fuera de rango");
                    forth_draw_rect(f,(int)args[0],(int)args[1],(int)args[2],(int)args[3],(int)args[4]);
                }
                break;
            case OP_DUP: if (forth_need(f, pc, 1) || forth_push(f, pc, f->stack[f->sp - 1])) return -1; break;
            case OP_DROP: if (forth_need(f, pc, 1)) return -1; f->sp--; break;
            case OP_SWAP:
                if (forth_need(f, pc, 2)) return -1;
                a = f->stack[f->sp - 1]; f->stack[f->sp - 1] = f->stack[f->sp - 2]; f->stack[f->sp - 2] = a;
                break;
            case OP_OVER: if (forth_need(f, pc, 2) || forth_push(f, pc, f->stack[f->sp - 2])) return -1; break;
            case OP_ZERO_EQUAL:
                if (forth_need(f, pc, 1)) return -1;
                f->stack[f->sp - 1] = f->stack[f->sp - 1] == 0 ? -1 : 0;
                break;
            default:
                /* Las operaciones binarias consumen dos valores de la pila. */
                if (forth_need(f, pc, 2)) return -1;
                b = f->stack[--f->sp]; a = f->stack[--f->sp];
                if ((t->opcode == OP_DIV || t->opcode == OP_MOD) && (!b || (a == LONG_MIN && b == -1)))
                    return forth_error(f, pc, "division invalida");
                switch (t->opcode) {
                    case OP_ADD: value = (long)((unsigned long)a + (unsigned long)b); break;
                    case OP_SUB: value = (long)((unsigned long)a - (unsigned long)b); break;
                    case OP_MUL: value = (long)((unsigned long)a * (unsigned long)b); break;
                    case OP_DIV: value = a / b; break;
                    case OP_MOD: value = a % b; break;
                    case OP_EQUAL: value = a == b ? -1 : 0; break;
                    case OP_LESS: value = a < b ? -1 : 0; break;
                    case OP_GREATER: value = a > b ? -1 : 0; break;
                    default: return forth_error(f, pc, "codigo de operacion invalido");
                }
                if (forth_push(f, pc, value)) return -1;
        }
    }
    return 0;
}

/* Ejecuta las instrucciones principales y omite los cuerpos de definición. */
int extra_apps_forth_run(extra_apps_forth *f)
{
    size_t i;
    unsigned long steps = 0;

    if (!f) return -1;
    f->sp = 0;
    if (f->error[0]) return -1;

    for (i = 0; i < f->count; i++) {
        if (f->tokens[i].opcode == OP_VARIABLE) {
            i += f->tokens[i].skip;
            continue;
        }

        if (f->tokens[i].opcode == OP_SKIP_DEFINITION) {
            i = (size_t)f->tokens[i].operand;
            continue;
        }
        if (forth_execute(f, i, i + 1, 0, &steps)) return -1;
    }

    fflush(stdout);
    return 0;
}

/* Invoca una entrada de la aplicación con su ventana, tecla y callbacks. */
int extra_apps_forth_call(extra_apps_forth *f, const char *word, void *window,
                          int key, extra_apps_draw_char draw_char,
                          extra_apps_draw_pixel draw_pixel)
{
    int target;
    unsigned long steps = 0;

    if (!f || !word || f->error[0]) return -1;

    target = forth_find(f, word);
    if (target < 0) return 0;

    f->window = window;
    f->key = key;
    f->draw_char = draw_char;
    f->draw_pixel = draw_pixel;
    if (!strcmp(word, "ON-OVERLAY")) f->frame++;
    f->sp = 0;

    return forth_execute(f, (size_t)target, f->count, 0, &steps);
}

/* Indica si una app implementa una entrada opcional, como ON-OVERLAY. */
int extra_apps_forth_has_word(extra_apps_forth *f, const char *word)
{
    return f && word && forth_find(f, word) >= 0;
}

/* Consulta la preferencia de repetición solicitada por la aplicación. */
int extra_apps_forth_key_no_repeat(const extra_apps_forth *f)
{
    return f && f->key_no_repeat;
}

/* Instala el generador de tonos que usará la palabra TONE. */
void extra_apps_forth_set_tone_callback(extra_apps_forth *f,extra_apps_play_tone callback)
{
    if (f) f->play_tone=callback;
}

/* Instala la consulta del estado del generador de audio del anfitrión. */
void extra_apps_forth_set_tone_active_callback(extra_apps_forth *f,extra_apps_tone_active callback)
{
    if (f) f->tone_active=callback;
}

/* Instala una consulta no bloqueante del teclado del anfitrión. */
void extra_apps_forth_set_key_callback(extra_apps_forth *f,extra_apps_read_key callback)
{
    if (f) f->read_key=callback;
}

/* Asocia las consultas de vídeo y ratón del anfitrión. */
void extra_apps_forth_set_screen_query_callback(extra_apps_forth *f,extra_apps_screen_query callback)
{
    if (f) f->screen_query=callback;
}

/* Asocia el dibujo de muestras de cualquier índice de la paleta. */
void extra_apps_forth_set_palette_rect_callback(extra_apps_forth *f,extra_apps_draw_palette_rect callback)
{
    if (f) f->draw_palette_rect=callback;
}

/* Asocia el dibujo de líneas con índices de la paleta del anfitrión. */
void extra_apps_forth_set_palette_line_callback(extra_apps_forth *f,extra_apps_draw_palette_line callback)
{
    if (f) f->draw_palette_line=callback;
}

/* Devuelve el nombre público almacenado en el fuente o binario. */
const char *extra_apps_forth_name(const extra_apps_forth *f)
{
    return f ? f->app_name : NULL;
}

/* Devuelve el título visible almacenado en el fuente o binario. */
const char *extra_apps_forth_title(const extra_apps_forth *f)
{
    return f ? f->app_title : NULL;
}

/* Entrega la geometría declarada al gestor de ventanas. */
void extra_apps_forth_window_size(const extra_apps_forth *f,int *width,int *height)
{
    if (width) *width=f ? f->window_width : 0;
    if (height) *height=f ? f->window_height : 0;
}

/* Entrega la altura total declarada, independiente de la altura visible. */
int extra_apps_forth_window_total_height(const extra_apps_forth *f)
{
    return f ? f->window_total_height : 0;
}

/* Expone el último error de carga, compilación o ejecución. */
const char *extra_apps_forth_error(const extra_apps_forth *f)
{
    return f ? f->error : "interprete no cargado";
}

/* Libera los tokens y el estado privado de una aplicación. */
void extra_apps_forth_free(extra_apps_forth *f)
{
    if (f) { free(f->tokens); free(f); }
}
