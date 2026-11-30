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
#define FORTH_MAX_DEPTH 64

/* Cada palabra compilada se ejecuta mediante este código numérico. */
typedef enum {
    OP_NOP, OP_SKIP_DEFINITION, OP_LITERAL, OP_STRING, OP_STRING_REF, OP_CALL, OP_RETURN, OP_JUMP_ZERO, OP_JUMP,
    OP_PRINT, OP_EMIT, OP_CR, OP_DUP, OP_DROP, OP_SWAP, OP_OVER,
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD, OP_EQUAL, OP_LESS, OP_GREATER, OP_ZERO_EQUAL,
    OP_VARIABLE, OP_ADDRESS, OP_FETCH, OP_STORE, OP_KEY, OP_FRAME, OP_CHAR, OP_PIXEL, OP_TEXT,
    OP_RANDOM
} forth_opcode;

/* El texto se conserva para los literales de cadena y los diagnósticos. */
typedef struct {
    char text[EXTRA_APPS_TOKEN_SIZE];
    int line;
    forth_opcode opcode;
    long operand;
} forth_token;

/* Cada aplicación mantiene sus tokens, su pila y su último error. */
struct extra_apps_forth {
    forth_token *tokens;
    size_t count;
    long stack[EXTRA_APPS_STACK_SIZE];
    int sp;
    char error[256];
    long variables[256];
    int variable_count;
    void *window;
    int key;
    unsigned long frame;
    unsigned long random_state;
    extra_apps_draw_char draw_char;
    extra_apps_draw_pixel draw_pixel;
};

/* Tabla de nombres usada solo durante la compilación del archivo. */
static const struct { const char *name; forth_opcode opcode; } forth_primitives[] = {
    {".", OP_PRINT}, {"EMIT", OP_EMIT}, {"CR", OP_CR},
    {"DUP", OP_DUP}, {"DROP", OP_DROP}, {"SWAP", OP_SWAP}, {"OVER", OP_OVER},
    {"+", OP_ADD}, {"-", OP_SUB}, {"*", OP_MUL}, {"/", OP_DIV},
    {"MOD", OP_MOD}, {"=", OP_EQUAL}, {"<", OP_LESS}, {">", OP_GREATER}, {"0=", OP_ZERO_EQUAL},
    {"@", OP_FETCH}, {"!", OP_STORE}, {"KEY", OP_KEY}, {"FRAME", OP_FRAME},
    {"WINDOW-CHAR", OP_CHAR}, {"WINDOW-PIXEL", OP_PIXEL}, {"WINDOW-TEXT", OP_TEXT},
    {"RANDOM", OP_RANDOM}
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
        if (!strcmp(t->text, "VARIABLE") || !strcmp(t->text, "ARRAY")) {
            int cells = 1;

            if (!strcmp(t->text, "ARRAY")) {
                char *end;
                long requested_cells;

                if (i + 2 >= f->count) return forth_error(f, i, "falta longitud de ARRAY");

                errno = 0;
                requested_cells = strtol(f->tokens[i + 2].text, &end, 10);
                if (*end || errno == ERANGE || requested_cells < 1 || requested_cells > 256)
                    return forth_error(f, i, "longitud de ARRAY invalida");

                cells = (int)requested_cells;
            }

            if (in_definition || i + 1 == f->count || cells > 256 - f->variable_count)
                return forth_error(f, i, "declaracion de variable invalida");

            t->opcode = OP_VARIABLE;
            t->operand = f->variable_count;
            f->variable_count += cells;
            f->tokens[++i].opcode = OP_NOP;
            if (cells != 1 || !strcmp(t->text, "ARRAY")) f->tokens[++i].opcode = OP_NOP;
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
    return 0;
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
            case OP_FRAME: if (forth_push(f, pc, (long)f->frame)) return -1; break;
            case OP_RANDOM:
                if (forth_need(f, pc, 1)) return -1;

                a = f->stack[f->sp - 1];
                if (a <= 0) return forth_error(f, pc, "limite de RANDOM invalido");

                /* RANDOM sustituye n por un valor entre cero y n menos uno. */
                f->random_state = f->random_state * 1664525UL + 1013904223UL;
                f->stack[f->sp - 1] = (long)((f->random_state >> 8) % (unsigned long)a);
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
                if (t->opcode == OP_PIXEL && f->draw_pixel) f->draw_pixel(f->window, (int)a, (int)b, (int)value);
                if (t->opcode == OP_TEXT) {
                    const char *string;
                    int x = (int)a;

                    if (value < 0 || (size_t)value >= f->count || f->tokens[value].opcode != OP_STRING_REF)
                        return forth_error(f, pc, "cadena de ventana invalida");

                    string = f->tokens[value].text + 2;
                    while (*string && f->draw_char) f->draw_char(f->window, x++, (int)b, (unsigned char)*string++);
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
            i += !strcmp(f->tokens[i].text, "ARRAY") ? 2 : 1;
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
