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

/*
   Menu settings entries
*/

//
// Archivo para entradas de menu de settings, excluyendo funciones auxiliares de soporte de menu
// Las funciones auxiliares de menu estan en menu.c
//


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdarg.h>
#include <dirent.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <errno.h>


#include "zxvision.h"
#include "zxvision_topbar.h"
#include "menu_items_settings.h"
#include "menu_items.h"
#include "menu_items_storage.h"
#include "menu_filesel.h"
#include "menu_file_viewer_browser.h"
#include "menu_debug_cpu.h"
#include "screen.h"
#include "screen_fx.h"
#include "cpu.h"
#include "start.h"
#include "debug.h"
#include "zx8081.h"
#include "ay38912.h"
#include "tape.h"
#include "audio.h"
#include "timer.h"
#include "snap.h"
#include "operaciones.h"
#include "disassemble.h"
#include "utils.h"
#include "utils_math.h"
#include "contend.h"
#include "joystick.h"
#include "ula.h"
#include "printers.h"
#include "realjoystick.h"
#include "scrstdout.h"
#include "z88.h"
#include "ulaplus.h"
#include "autoselectoptions.h"
#include "zxuno.h"
#include "charset.h"
#include "chardetect.h"
#include "textspeech.h"
#include "mmc.h"
#include "ide.h"
#include "divmmc.h"
#include "divide.h"
#include "diviface.h"
#include "zxpand.h"
#include "spectra.h"
#include "spritechip.h"
#include "jupiterace.h"
#include "timex.h"
#include "chloe.h"
#include "prism.h"
#include "cpc.h"
#include "sam.h"
#include "atomlite.h"
#include "if1.h"
#include "pd765.h"
#include "tbblue.h"
#include "dandanator.h"
#include "superupgrade.h"
#include "m68k.h"
#include "remote.h"
#include "snap_rzx.h"
#include "scmp.h"
#include "esxdos_handler.h"
#include "tsconf.h"
#include "kartusho.h"
#include "ifrom.h"
#include "spritefinder.h"
#include "snap_spg.h"
#include "betadisk.h"
#include "tape_tzx.h"
#include "snap_zsf.h"
#include "compileoptions.h"
#include "settings.h"
#include "datagear.h"
#include "assemble.h"
#include "expression_parser.h"
#include "uartbridge.h"
#include "zeng.h"
#include "zeng_online.h"
#include "network.h"
#include "stats.h"
#include "vdp_9918a.h"
#include "msx.h"
#include "coleco.h"
#include "sg1000.h"
#include "sms.h"
#include "sn76489an.h"
#include "svi.h"
#include "ql_qdos_handler.h"
#include "ql_i8049.h"
#include "ql_zx8302.h"
#include "gs.h"
#include "zvfs.h"
#include "vdp_9918a_sms.h"
#include "snap_ram.h"
#include "sensors.h"
#include "samram.h"
#include "snap_zx8081.h"
#include "menu_bitmaps.h"
#include "pcw.h"
#include "tv.h"
#include "qsound.h"
#include "baseconf.h"
#include "scorpion.h"



#ifdef COMPILE_ALSA
#include "audioalsa.h"
#endif


#ifdef COMPILE_ONEBITSPEAKER
#include "audioonebitspeaker.h"
#endif


#if defined(__APPLE__)
    #include <sys/syslimits.h>

    #include <sys/resource.h>

#endif


#ifdef COMPILE_CURSES
    #include "scrcurses.h"
#endif

#ifdef COMPILE_AA
    #include "scraa.h"
#endif

#ifdef COMPILE_STDOUT
    #include "scrstdout.h"
#endif


#ifdef COMPILE_XWINDOWS
    #include "scrxwindows.h"
#endif

#ifdef COMPILE_CURSESW
    #include "cursesw_ext.h"
#endif



//Opciones seleccionadas para cada menu
int settings_opcion_seleccionada=0;
int settings_config_file_opcion_seleccionada=0;
int change_video_driver_opcion_seleccionada=0;
int window_settings_opcion_seleccionada=0;
int main_window_settings_opcion_seleccionada=0;
int zxvision_settings_opcion_seleccionada=0;
int settings_snapshot_opcion_seleccionada=0;
int hardware_realjoystick_opcion_seleccionada=0;
int hardware_realjoystick_event_opcion_seleccionada=0;
int hardware_realjoystick_keys_opcion_seleccionada=0;
int special_fx_settings_opcion_seleccionada=0;
int osd_settings_opcion_seleccionada=0;
int external_tools_config_opcion_seleccionada=0;
int hardware_set_f_functions_opcion_seleccionada=0;
int hardware_set_f_func_action_opcion_seleccionada=0;
int settings_debug_opcion_seleccionada=0;
int settings_audio_opcion_seleccionada=0;
int change_audio_driver_opcion_seleccionada=0;
int hardware_advanced_opcion_seleccionada=0;
int ula_settings_opcion_seleccionada=0;
int hardware_memory_settings_opcion_seleccionada=0;
int hardware_printers_opcion_seleccionada=0;
int hardware_settings_opcion_seleccionada=0;
int keyboard_settings_opcion_seleccionada=0;
int hardware_redefine_keys_opcion_seleccionada=0;
int settings_tape_opcion_seleccionada=0;
int settings_storage_opcion_seleccionada=0;
int textdrivers_settings_opcion_seleccionada=0;
int colour_settings_opcion_seleccionada=0;
int settings_display_opcion_seleccionada=0;
int accessibility_settings_opcion_seleccionada=0;
int chardetection_settings_opcion_seleccionada=0;
int textspeech_opcion_seleccionada=0;
int accessibility_menu_opcion_seleccionada=0;
int userdef_button_func_action_opcion_seleccionada=0;
int zxdesktop_set_userdef_buttons_functions_opcion_seleccionada=0;
int ext_desktop_settings_opcion_seleccionada=0;
int cpu_settings_opcion_seleccionada=0;
int zxdesktop_set_configurable_icons_opcion_seleccionada=0;
int fileselector_settings_opcion_seleccionada=0;
int debug_verbose_filter_opcion_seleccionada=0;
int settings_statistics_opcion_seleccionada=0;
int menu_tbblue_hardware_id_opcion_seleccionada=0;
int network_settings_opcion_seleccionada=0;
int zeng_online_server_opcion_seleccionada=0;
int settings_danger_zone_opcion_seleccionada=0;
int hardware_realjoystick_steering_opcion_seleccionada=0;
int settings_apps_opcion_seleccionada=0;
int settings_windows_features_opcion_seleccionada=0;
int settings_tv_opcion_seleccionada=0;
int hardware_joystick_settings_opcion_seleccionada=0;
int hardware_settings_optical_input_opcion_seleccionada=0;
int hardware_settings_mouse_opcion_seleccionada=0;
int hardware_settings_dma_opcion_seleccionada=0;
int hardware_settings_spectrum_next_opcion_seleccionada=0;
int main_window_special_effects_opcion_seleccionada=0;
int main_window_special_effects_change=0;
int main_window_special_effects_group_opcion_seleccionada=0;
int settings_smartload_opcion_seleccionada=0;
int topmenu_items_visibility_opcion_seleccionada=0;
int hardware_realjoystick_actions_opcion_seleccionada=0;
int hardware_rtc_settings_opcion_seleccionada=0;
int settings_hardware_baseconf_opcion_seleccionada=0;
//Fin opciones seleccionadas para cada menu


void menu_settings_storage(MENU_ITEM_PARAMETERS);

//aofile. aofilename apuntara aqui
char aofilename_file[PATH_MAX];

//archivo zxprinter bitmap
char zxprinter_bitmap_filename_buffer[PATH_MAX];
//archivo zxprinter texto ocr
char zxprinter_ocr_filename_buffer[PATH_MAX];

//vofile. vofilename apuntara aqui
char vofilename_file[PATH_MAX];



int menu_cond_zx81(void)
{
        if (MACHINE_IS_ZX81_TYPE) return 1;
        return 0;
}

int menu_cond_zx81_realvideo(void)
{
        if (menu_cond_zx81()==0) return 0;
        return rainbow_enabled.v;

}

int menu_cond_realvideo(void)
{
    return rainbow_enabled.v;

}




int menu_cond_zx8081(void)
{
    if (MACHINE_IS_ZX8081) return 1;
    return 0;
}

int menu_cond_zx8081_realvideo(void)
{
    if (menu_cond_zx8081()==0) return 0;
    return rainbow_enabled.v;
}

int menu_cond_zx8081_wrx(void)
{
        if (menu_cond_zx8081()==0) return 0;
        return wrx_present.v;
}



int menu_cond_zx8081_no_realvideo(void)
{
        if (menu_cond_zx8081()==0) return 0;
        return !rainbow_enabled.v;
}

int menu_cond_curses(void)
{
    if (!strcmp(scr_new_driver_name,"curses")) return 1;
    return 0;
}

int menu_cond_stdout(void)
{
        if (!strcmp(scr_new_driver_name,"stdout")) return 1;

        return 0;
}

int menu_cond_simpletext(void)
{
        if (!strcmp(scr_new_driver_name,"simpletext")) return 1;

        return 0;
}



/*
int menu_cond_no_stdout(void)
{
        //esto solo se permite en drivers xwindows, caca, aa, curses. NO en stdout
        if (!strcmp(scr_new_driver_name,"stdout")) return 0;
        return 1;
}
*/

int menu_cond_no_curses_no_stdout(void)
{
        //esto solo se permite en drivers xwindows, caca, aa. NO en curses ni stdout
        if (!strcmp(scr_new_driver_name,"curses")) return 0;
        if (!strcmp(scr_new_driver_name,"stdout")) return 0;
    return 1;
}




int menu_cond_zx8081_no_curses_no_stdout(void)
{
    if (!menu_cond_zx8081()) return 0;
    return menu_cond_no_curses_no_stdout();

}

int menu_cond_wrx(void)
{
    return wrx_present.v;
}



int menu_display_rainbow_cond(void)
{
    //if (MACHINE_IS_Z88) return 0;
    return 1;
}

void menu_settings_config_file_save_config(MENU_ITEM_PARAMETERS)
{
    if (util_write_configfile()) {
        menu_generic_message_splash("Save configuration","OK. Configuration saved");
    };
}

void menu_settings_config_file_save_on_exit(MENU_ITEM_PARAMETERS)
{
    if (save_configuration_file_on_exit.v) {
        if (menu_confirm_yesno_texto("Write configuration","To disable setting saveconf")==0) return;
        save_configuration_file_on_exit.v=0;
        util_write_configfile();
        menu_generic_message_splash("Save configuration","OK. Configuration saved");
    }
    else save_configuration_file_on_exit.v=1;
}

void menu_settings_config_file_show(MENU_ITEM_PARAMETERS)
{
                          char configfile[PATH_MAX];

                                if (util_get_configfile_name(configfile)==0)  {
                    menu_warn_message("Unknown configuration file");
                                }
    else {
        menu_file_viewer_read_text_file("Config file",configfile);
    }
}

void menu_settings_config_file_show_location(MENU_ITEM_PARAMETERS)
{

    char configfile[PATH_MAX];

    if (util_get_configfile_name(configfile)==0)  {
        sprintf(configfile,"Unknown");
    }

    menu_generic_message_format("Config Path",configfile);
}


void menu_settings_config_file_delete(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno_texto("Delete configuration file","Need to exit. Sure?")==0) return;

    //util_create_sample_configfile(1);

    //Realmente borramos el archivo de configuración y se generará desde cero. Así también saldrá el asistente de primera vez
    char configfile[PATH_MAX];

    if (util_get_configfile_name(configfile)==0)  {
        menu_error_message("Error getting config file path");
        return;
    }

    unlink(configfile);

    //menu_warn_message("Configuration settings reset to defaults. Press enter to close ZEsarUX. You should start ZEsarUX again to generate default configuration");
    menu_warn_message("Configuration file deleted. Press enter to close ZEsarUX. You should start ZEsarUX again to generate default configuration");

    //Y nos aseguramos que al salir no se guarde configuración con lo que tenemos en memoria
    save_configuration_file_on_exit.v=0;
    end_emulator_autosave_snapshot();

}

void menu_settings_config_file_change_location(MENU_ITEM_PARAMETERS)
{

    char *filtros[2];

    filtros[0]="";
    filtros[1]=0;

    char new_config_file[PATH_MAX];

    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio del configfile
    char current_config_file[PATH_MAX];
    util_get_configfile_name(current_config_file);

    char directorio[PATH_MAX];
    util_get_dir(current_config_file,directorio);
    debug_printf (VERBOSE_INFO,"Last directory: %s",directorio);

    //cambiamos a ese directorio, siempre que no sea nulo
    if (directorio[0]!=0) {
        debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
        zvfs_chdir(directorio);
    }


    int ret;

    ret=menu_filesel_save("Select config file",filtros,new_config_file);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);


    if (ret==1) {
        strcpy (customconfigfile_from_menu,new_config_file);
        customconfigfile=customconfigfile_from_menu;
        menu_generic_message_splash("Change config file path","OK. Path changed");
    }

}


//menu config_file settings
void menu_settings_config_file(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_settings_config_file;
        menu_item item_seleccionado;
    int retorno_menu;
        do {



        menu_add_item_menu_inicial_format(&array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_save_on_exit,NULL,"~~Autosave on exit");
        menu_add_item_menu_spanish_catalan(array_menu_settings_config_file,"~~Autosalvar al salir","~~Autosalvar al sortir");
        menu_add_item_menu_prefijo_format(array_menu_settings_config_file,"[%c] ",(save_configuration_file_on_exit.v ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_config_file,'a');
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"Auto save configuration on exit emulator");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"Auto save configuration on exit emulator and overwrite it. Note: not all settings are saved");

        menu_add_item_menu_en_es_ca(array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_save_config,NULL,
            "    ~~Save configuration","    ~~Salvar configuración","    ~~Salvar configuració");
        menu_add_item_menu_shortcut(array_menu_settings_config_file,'s');
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"Overwrite your configuration file with current settings");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"Overwrite your configuration file with current settings");
        menu_add_item_menu_es_avanzado(array_menu_settings_config_file);


        menu_add_item_menu_en_es_ca(array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_show,NULL,
            "    ~~View config file","    ~~Ver archivo configuración","    ~~Veure arxiu configuració");
        menu_add_item_menu_shortcut(array_menu_settings_config_file,'v');
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"View configuration file");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"View configuration file");
        menu_add_item_menu_add_flags(array_menu_settings_config_file,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_en_es_ca(array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_show_location,NULL,
            "    Show config file ~~path","    Ver ~~path archivo configuración","    Veure ~~path arxiu configuració");
        menu_add_item_menu_shortcut(array_menu_settings_config_file,'p');
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"Show config file location");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"Show config file location");
        menu_add_item_menu_add_flags(array_menu_settings_config_file,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_en_es_ca(array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_change_location,NULL,
            "    ~~Change config file path","    ~~Cambiar path archivo configuración","    ~~Canviar path arxiu configuració");
        menu_add_item_menu_shortcut(array_menu_settings_config_file,'c');
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"Change config file location");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"Change config file location. "
            "If you want to use this config file on startup instead of the default .zesaruxrc file you must launch ZEsarUX with setting --configfile");
        menu_add_item_menu_add_flags(array_menu_settings_config_file,MENU_ITEM_FLAG_GENERA_VENTANA|MENU_ITEM_FLAG_SE_CERRARA|MENU_ITEM_FLAG_ES_AVANZADO);

        menu_add_item_menu_separator(array_menu_settings_config_file);
        menu_add_item_menu_add_flags(array_menu_settings_config_file,MENU_ITEM_FLAG_ES_AVANZADO);

        menu_add_item_menu_en_es_ca(array_menu_settings_config_file,MENU_OPCION_NORMAL,menu_settings_config_file_delete,NULL,
            "    Delete config file","    Borrar archivo config","    Esborrar arxiu config");
        menu_add_item_menu_tooltip(array_menu_settings_config_file,"Delete configuration file");
        menu_add_item_menu_ayuda(array_menu_settings_config_file,"Delete configuration file");
        menu_add_item_menu_add_flags(array_menu_settings_config_file,MENU_ITEM_FLAG_ES_AVANZADO);



                menu_add_item_menu_separator(array_menu_settings_config_file);

        menu_add_ESC_item(array_menu_settings_config_file);

                retorno_menu=menu_dibuja_menu(&settings_config_file_opcion_seleccionada,&item_seleccionado,array_menu_settings_config_file,
                    "Configuration file","Archivo configuración","Arxiu configuració");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

int menu_interface_fullscreen_cond(void)
{
    if (ventana_fullscreen) return 0;
    return 1;
}

int menu_interface_border_cond(void)
{
    if (!menu_interface_fullscreen_cond()) return 0;

    if (!MACHINE_IS_Z88 && !MACHINE_IS_TSCONF && !MACHINE_IS_TBBLUE) {
        return 1;
    }

    else return 0;

}


int menu_interface_zoom_cond(void)
{
        if (ventana_fullscreen) return 0;
        return 1;
}

void menu_interface_frameskip(MENU_ITEM_PARAMETERS)
{

    menu_ventana_scanf_numero_enhanced("Frameskip",&frameskip,3,+1,0,49,0);


}

void menu_interface_autoframeskip(MENU_ITEM_PARAMETERS)
{
    autoframeskip.v ^=1;
}

void menu_interface_ignore_click_open_menu(MENU_ITEM_PARAMETERS)
{
    mouse_menu_ignore_click_open.v ^=1;
}

void menu_interface_border(MENU_ITEM_PARAMETERS)
{

    //Esperar a que no estemos redibujando pantalla
    //while (sem_screen_refresh_reallocate_layers) {
    //	printf ("-----Waiting until redraw and realloc functions finish\n");
    //}

        debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;

    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);



    if (border_enabled.v) disable_border();
    else enable_border();

        //scr_init_pantalla();

    //printf ("--antes de init pantalla\n");

    screen_init_pantalla_and_others_and_realjoystick();

    //printf ("--despues de init pantalla\n");

    debug_printf(VERBOSE_INFO,"Creating Screen");

    //printf ("--antes de init footer\n");
    menu_init_footer();
    //printf ("--despues de init footer\n");

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);

    //printf ("--despues de restore overlay\n");

    debug_printf (VERBOSE_DEBUG,"Rearrange zxvision windows after changing border settings");
    zxvision_rearrange_background_windows(0,1);

    zxvision_check_all_configurable_icons_positions(0);

}



void menu_interface_ql_display_proportion(MENU_ITEM_PARAMETERS)
{



    debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;

    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);


    ql_pantalla_proporcion_real++;
    if (ql_pantalla_proporcion_real>2) ql_pantalla_proporcion_real=0;

    recalcular_get_total_ancho_rainbow();
    recalcular_get_total_alto_rainbow();

    init_rainbow();



    screen_init_pantalla_and_others_and_realjoystick();


    debug_printf(VERBOSE_INFO,"Creating Screen");

    if (menu_footer) menu_init_footer();

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);


    debug_printf (VERBOSE_DEBUG,"Rearrange zxvision windows after changing ql display proportion settings");
    zxvision_rearrange_background_windows(0,1);

    zxvision_check_all_configurable_icons_positions(0);

}



//Para guardar las ventanas que estaban abiertas antes de pasar a full screen
int total_config_window_geometry_antes_fullscreen=0;
saved_config_window_geometry saved_config_window_geometry_array_antes_fullscreen[MAX_CONFIG_WINDOW_GEOMETRY];

int menu_interface_fullscreen_total_ventanas_abiertas=0;
char menu_interface_fullscreen_ventanas_abiertas_nombres[MAX_CONFIG_WINDOW_GEOMETRY][MAX_NAME_WINDOW_GEOMETRY];

void menu_interface_fullscreen_save_open_windows(void)
{
    //Guardar primero la geometria
    //memcpy es lo mas facil
    int tamanyo=sizeof(saved_config_window_geometry_array_antes_fullscreen);

    memcpy(saved_config_window_geometry_array_antes_fullscreen,saved_config_window_geometry_array,tamanyo);

    total_config_window_geometry_antes_fullscreen=total_config_window_geometry;

    //Guardar ahora la lista de ventanas abiertas
    menu_interface_fullscreen_total_ventanas_abiertas=0;

    //if (!menu_allow_background_windows) return;

    //if (!menu_multitarea) return;

    if (zxvision_current_window==NULL) return;


    //Primero ir a buscar la de abajo del todo
    zxvision_window *pointer_window;

    pointer_window=zxvision_find_first_window_below_this(zxvision_current_window);

    zxvision_window *initial_current_window=zxvision_current_window;

    //Y ahora de ahi hacia arriba
    int salir=0;
    do {

        //printf("Puntero ventana: %p\n",pointer_window);
        if (pointer_window==NULL) {
            debug_printf(VERBOSE_DEBUG,"Window is null. Exiting");
            salir=1;
        }
        else {
            if (pointer_window->can_be_backgrounded) {
                //Mirar su nombre de geometria
                char *nombre;

                nombre=pointer_window->geometry_name;
                if (nombre[0]!=0) {

                    strcpy(menu_interface_fullscreen_ventanas_abiertas_nombres[menu_interface_fullscreen_total_ventanas_abiertas],nombre);

                    menu_interface_fullscreen_total_ventanas_abiertas++;

                }
            }

            zxvision_window *next_window=pointer_window->next_window;

            //Si hemos llegado a la inicial, salimos
            if (pointer_window==initial_current_window) {
                //debug_printf(VERBOSE_DEBUG,"window was the last. Exiting");
                salir=1;
            }

            else {
                pointer_window=next_window;
            }

        }


    } while(!salir);



}

void menu_interface_fullscreen_restore_open_windows(void)
{

    //Restauramos primero la geometria

    //memcpy es lo mas facil
    int tamanyo=sizeof(saved_config_window_geometry_array_antes_fullscreen);

    memcpy(saved_config_window_geometry_array,saved_config_window_geometry_array_antes_fullscreen,tamanyo);

    total_config_window_geometry=total_config_window_geometry_antes_fullscreen;

    //Luego abrimos cada ventana


    int i;

    for (i=0;i<menu_interface_fullscreen_total_ventanas_abiertas;i++) {
        debug_printf(VERBOSE_INFO,"Restoring window that was open before full screen: %s",menu_interface_fullscreen_ventanas_abiertas_nombres[i]);
        zxvision_restore_one_window(menu_interface_fullscreen_ventanas_abiertas_nombres[i]);
    }
}





int border_state_before_full_screen=0;
int footer_state_before_full_screen=0;
int zxdesktop_estado_antes_fullscreen=0;

void menu_interface_fullscreen_enable(void)
{
    //Desactivar DAVID Desktop al pasar a full screen
    zxdesktop_estado_antes_fullscreen=screen_ext_desktop_enabled;
    if (zxdesktop_disable_on_full_screen) {
        if (screen_ext_desktop_enabled) {

            if (zxdesktop_restore_windows_after_full_screen) menu_interface_fullscreen_save_open_windows();

            menu_ext_desk_settings_enable(0);
        }


    }

    // desactivar border en las maquinas que es posible
    border_state_before_full_screen=border_enabled.v;

    if (border_enabled.v && disable_border_on_full_screen && menu_interface_border_cond() ) {
        menu_interface_border(0);
        //Estos scr_refresca_pantalla_solo_driver son necesarios en Mac por ejemplo, si no, no cambia bien cuando
        //desactiva footer y border... por que? a saber... esto es un poco buggy...
        scr_refresca_pantalla_solo_driver();
    }


    //desactivar footer
    if (menu_footer && disable_footer_on_full_screen) {
        footer_state_before_full_screen=menu_footer;
        menu_interface_footer(0);
        scr_refresca_pantalla_solo_driver();
    }
}

void menu_interface_fullscreen_disable(void)
{



    //activar footer
    if (menu_footer==0 && footer_state_before_full_screen && disable_footer_on_full_screen) {
        menu_interface_footer(0);
        scr_refresca_pantalla_solo_driver();
    }

    //activar border
    if (border_enabled.v==0 && border_state_before_full_screen && disable_border_on_full_screen) {
        menu_interface_border(0);
        scr_refresca_pantalla_solo_driver();
    }

    //Retornar DAVID Desktop estado al volver de full screen
    if (zxdesktop_disable_on_full_screen && zxdesktop_estado_antes_fullscreen) {
        if (!screen_ext_desktop_enabled) {
            menu_ext_desk_settings_enable(0);

            if (zxdesktop_restore_windows_after_full_screen) {
                menu_interface_fullscreen_restore_open_windows();
            }

        }
    }
}

void menu_interface_fullscreen(MENU_ITEM_PARAMETERS)
{

    if (ventana_fullscreen==0) {

        menu_interface_fullscreen_enable();

        scr_set_fullscreen();
    }

    else {
        scr_reset_fullscreen();

        menu_interface_fullscreen_disable();
    }

    clear_putpixel_cache();
    menu_init_footer();

}

//En milisegundos. 3 segundos
#define SWITCH_FULLSCREEN_MINIMUM_BETWEEN_CHANGES 3000

//Y empezamos con ese valor en negativo para que nada mas iniciar se pueda conmutar
int antes_menu_interface_switch_full_screen_timer=-SWITCH_FULLSCREEN_MINIMUM_BETWEEN_CHANGES;

void menu_interface_switch_full_screen(void)
{
    //Evitar que se pueda conmutar muy rápido de pantalla completa, por ejemplo con acciones de joystick pueden llegar dos eventos muy seguidos, sin haber
    //acabado de cambiar de pantalla completa antes de llegar el siguiente evento
    int delta=contador_segundo_infinito-antes_menu_interface_switch_full_screen_timer;
    if (delta>SWITCH_FULLSCREEN_MINIMUM_BETWEEN_CHANGES) {
        //printf("Cambio full screen\n");
        antes_menu_interface_switch_full_screen_timer=contador_segundo_infinito;
        menu_interface_fullscreen(0);
    }
}

void menu_setting_limit_menu_open(MENU_ITEM_PARAMETERS)
{
    menu_limit_menu_open.v ^=1;
}


void menu_interface_language(MENU_ITEM_PARAMETERS)
{
    gui_language++;

    if (gui_language>GUI_LANGUAGE_CATALAN) gui_language=0;

    menu_first_aid("language");

    //Reiniciar indice busqueda dado que ya no tiene sentido el idioma anterior
    //TODO: si se cambia el lenguaje por linea de comandos, el archivo de indice contendrá entradas con el idioma anterior
    zxvision_index_menu_init();
}

void menu_interface_zoom(MENU_ITEM_PARAMETERS)
{
    //char string_zoom[2];
    //int temp_zoom;

    //comprobaciones previas para no petar el sprintf
    if (zoom_x>9 || zoom_x<1) zoom_x=1;

    //sprintf (string_zoom,"%d",zoom_x);

    //int retorno=menu_ventana_scanf_numero("Window Zoom",string_zoom,2,+1,1,9,0,NULL);

    int valor=zoom_x;

    int retorno=menu_ventana_scanf_numero_enhanced("Zoom",&valor,2,+1,1,9,0);

    if (retorno>=0) {
        //temp_zoom=parse_string_to_number(string_zoom);

        //screen_set_window_zoom(temp_zoom,temp_zoom);
        screen_set_window_zoom(valor,valor);
    }

}

void menu_interface_zoom_width(MENU_ITEM_PARAMETERS)
{
    //char string_zoom[2];
    //int temp_zoom;

    //comprobaciones previas para no petar el sprintf
    if (zoom_x>9 || zoom_x<1) zoom_x=1;

    //sprintf (string_zoom,"%d",zoom_x);

    //int retorno=menu_ventana_scanf_numero("Window Zoom Width",string_zoom,2,+1,1,9,0,NULL);

    int valor=zoom_x;

    int retorno=menu_ventana_scanf_numero_enhanced("Window Zoom Width",&valor,2,+1,1,9,0);
    if (retorno>=0) {
        //temp_zoom=parse_string_to_number(string_zoom);

        //screen_set_window_zoom(temp_zoom,zoom_y);
        screen_set_window_zoom(valor,zoom_y);
    }

}

void menu_interface_zoom_height(MENU_ITEM_PARAMETERS)
{
    //char string_zoom[2];
    //int temp_zoom;

    //comprobaciones previas para no petar el sprintf
    if (zoom_y>9 || zoom_y<1) zoom_y=1;

    //sprintf (string_zoom,"%d",zoom_y);

    //int retorno=menu_ventana_scanf_numero("Window Zoom Height",string_zoom,2,+1,1,9,0,NULL);
    int valor=zoom_y;

    int retorno=menu_ventana_scanf_numero_enhanced("Window Zoom Height",&valor,2,+1,1,9,0);
    if (retorno>=0) {
        //temp_zoom=parse_string_to_number(string_zoom);

        //screen_set_window_zoom(zoom_x,temp_zoom);
        screen_set_window_zoom(zoom_x,valor);
    }

}

void menu_window_settings_reduce_075(MENU_ITEM_PARAMETERS)
{
    if (screen_reduction_factor==SCREEN_REDUCE_075) {
        screen_reduction_factor=SCREEN_REDUCE_050;
    }
    else if (screen_reduction_factor==SCREEN_REDUCE_050) {
        screen_reduction_factor=SCREEN_REDUCE_025;
    }
    else {
        screen_reduction_factor=SCREEN_REDUCE_075;
    }

    //Liberar buffers para borrar rastros de escalados 0.50/0.75
    //screen_special_effects_free_buffers();

    //enable_rainbow();
}



void menu_window_settings_reduce_075_050_antialias(MENU_ITEM_PARAMETERS)
{
    screen_reduce_antialias.v ^=1;
}



void menu_interface_footer(MENU_ITEM_PARAMETERS)
{



        debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;
    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);


        if (menu_footer==0) {
        enable_footer();
    }

        else {
                disable_footer();

        }


        modificado_border.v=1;
        debug_printf(VERBOSE_INFO,"Creating Screen");
        //scr_init_pantalla();
    screen_init_pantalla_and_others_and_realjoystick();


    if (menu_footer) menu_init_footer();

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);

}

void menu_interface_show_cpu_usage(MENU_ITEM_PARAMETERS)
{
    screen_show_cpu_usage.v ^=1;
    clear_putpixel_cache();
    if (!screen_show_cpu_usage.v) menu_init_footer();
}

void menu_interface_show_fps(MENU_ITEM_PARAMETERS)
{
    screen_show_fps.v ^=1;
    clear_putpixel_cache();
    if (!screen_show_fps.v) menu_init_footer();
}

void menu_interface_show_cpu_temp(MENU_ITEM_PARAMETERS)
{
    screen_show_cpu_temp.v ^=1;
    clear_putpixel_cache();
    if (!screen_show_cpu_temp.v) menu_init_footer();
}


int num_menu_scr_driver;
int num_previo_menu_scr_driver;


//Determina cual es el video driver actual
void menu_change_video_driver_get(void)
{
    int i;
        for (i=0;i<num_scr_driver_array;i++) {
        if (!strcmp(scr_new_driver_name,scr_driver_array[i].driver_name)) {
            num_menu_scr_driver=i;
            num_previo_menu_scr_driver=i;
            return;
        }

        }

}

void menu_change_video_driver_change(MENU_ITEM_PARAMETERS)
{
    num_menu_scr_driver++;
    if (num_menu_scr_driver==num_scr_driver_array) num_menu_scr_driver=0;
}

void menu_change_video_driver_apply(MENU_ITEM_PARAMETERS)
{

    //Si driver null, avisar
    if (!strcmp(scr_driver_array[num_menu_scr_driver].driver_name,"null")) {
        if (menu_confirm_yesno_texto("Driver is null","Sure?")==0) return;
    }

    //Si driver es cocoa, no dejar cambiar a cocoa
    if (!strcmp(scr_driver_array[num_menu_scr_driver].driver_name,"cocoa")) {
        debug_printf(VERBOSE_ERR,"You can not set cocoa driver from menu. "
                "You must start emulator with cocoa driver (with --vo cocoa or without any --vo setting)");
        return;
    }


    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
    void (*previous_function)(void);
    int menu_antes;

    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);



    screen_reset_scr_driver_params();

    int (*funcion_init) ();
    int (*funcion_set) ();

    funcion_init=scr_driver_array[num_menu_scr_driver].funcion_init;
    funcion_set=scr_driver_array[num_menu_scr_driver].funcion_set;

    int resultado=funcion_init();
    set_menu_gui_zoom();
    clear_putpixel_cache();

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);


    if ( resultado == 0 ) {
        funcion_set();
        menu_generic_message_splash("Apply Driver","OK. Driver applied");
        //Y salimos de todos los menus
        salir_todos_menus=1;

    }

    else {
        debug_printf(VERBOSE_ERR,"Can not set video driver. Restoring to previous driver %s",scr_new_driver_name);
        menu_change_video_driver_get();


        screen_end_pantalla_save_overlay(&previous_function,&menu_antes);


        //Restaurar video driver
        screen_reset_scr_driver_params();
        funcion_init=scr_driver_array[num_previo_menu_scr_driver].funcion_init;
        set_menu_gui_zoom();

        funcion_set=scr_driver_array[num_previo_menu_scr_driver].funcion_set;

        funcion_init();
        clear_putpixel_cache();
        funcion_set();


        screen_restart_pantalla_restore_overlay(previous_function,menu_antes);
    }

    //Por si por ejemplo cambiamos a driver SDL, aparece timer SDL y se seleccionara si esta en auto
    timer_restart();

    //scr_init_pantalla();

    modificado_border.v=1;

    menu_init_footer();


    if (!strcmp(scr_new_driver_name,"aa")) {
        menu_generic_message_format("Warning","Remember that on aa video driver, menu is opened with %s",openmenu_key_message);
    }

    //TODO
    //Para aalib, tanto aqui como en cambio de border, no se ve el cursor del menu .... en cuanto se redimensiona la ventana, se arregla


}

void menu_change_video_driver(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_change_video_driver;
        menu_item item_seleccionado;
        int retorno_menu;

    menu_change_video_driver_get();

        do {

                menu_add_item_menu_inicial_format(&array_menu_change_video_driver,MENU_OPCION_NORMAL,menu_change_video_driver_change,NULL,"Video Driver: %s",scr_driver_array[num_menu_scr_driver].driver_name );

                menu_add_item_menu_format(array_menu_change_video_driver,MENU_OPCION_NORMAL,menu_change_video_driver_apply,NULL,"Apply Driver" );

                menu_add_item_menu_separator(array_menu_change_video_driver);
                //menu_add_item_menu(array_menu_change_video_driver,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_change_video_driver);

                retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&change_video_driver_opcion_seleccionada,&item_seleccionado,array_menu_change_video_driver,"Change Video Driver" );



                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}

int menu_change_video_driver_cond(void)
{
    if (ventana_fullscreen) return 0;
    else return 1;
}


void menu_interface_flash(MENU_ITEM_PARAMETERS)
{
    disable_change_flash.v ^=1;
}

void menu_interface_no_autoframeskip_move_windows(MENU_ITEM_PARAMETERS)
{
    auto_frameskip_even_when_movin_windows.v ^=1;
}

void menu_change_online_download_path(MENU_ITEM_PARAMETERS)
{
    menu_storage_string_root_dir(online_download_path);
}

void menu_interface_frameskip_draw_zxdesktop_background(MENU_ITEM_PARAMETERS)
{
    frameskip_draw_zxdesktop_background.v ^=1;
}

void menu_interface_zoom_autochange_big_display(MENU_ITEM_PARAMETERS)
{
    autochange_zoom_big_display.v ^=1;
}

void menu_interface_rpi_performance_params(MENU_ITEM_PARAMETERS)
{
    cambio_parametros_maquinas_lentas.v ^=1;
}

void menu_ext_desk_settings_disable_on_fullscreen(MENU_ITEM_PARAMETERS)
{
    zxdesktop_disable_on_full_screen ^=1;
}

void menu_ext_desk_settings_restore_windows_after_full_screen(MENU_ITEM_PARAMETERS)
{
    zxdesktop_restore_windows_after_full_screen ^=1;
}

void menu_general_settings_disable_border_on_full_screen(MENU_ITEM_PARAMETERS)
{
    disable_border_on_full_screen ^=1;
}

void menu_general_settings_disable_footer_on_full_screen(MENU_ITEM_PARAMETERS)
{
    disable_footer_on_full_screen ^=1;
}

void menu_interface_logo_type(MENU_ITEM_PARAMETERS)
{
    xanniversary_logo.v ^=1;

    clear_putpixel_cache();
    menu_init_footer();
}

void menu_reset_index_search(MENU_ITEM_PARAMETERS)
{

    if (!menu_confirm_yesno("Reset search index")) return;

    //Nota: realmente habria que liberar toda la memoria del indice actual,
    //pero como esto se lanza puntualmente, da un poco igual, se creara indice desde cero apuntando a otra memoria,
    //y el anterior indice se quedara ocupando espacio
    zxvision_index_menu_init();

    menu_generic_message_splash("Reset search index","OK. Index reset");
}

void menu_enable_index_search(MENU_ITEM_PARAMETERS)
{
    index_menu_enabled.v ^=1;
}

void menu_interface_welcome_message(MENU_ITEM_PARAMETERS)
{
    opcion_no_welcome_message.v ^=1;
}

void menu_interface_fast_welcome_message(MENU_ITEM_PARAMETERS)
{
    opcion_fast_welcome_message.v ^=1;
}

void menu_full_index_search(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Full index scan")) {
        zxvision_index_menu_init();

        menu_dibuja_menu_recorrer_menus=1;

        if (zxvision_topbar_menu_enabled.v) {
            zxvision_generic_message("Full index scan","Press a key. Then open Main Menu (Z) and enjoy the party...");
        }

        else {
            zxvision_generic_message("Full index scan","Press a key. Then press F5 and enjoy the party...");
        }

        force_menu_dibuja_menu_recorrer_menus=1;

        salir_todos_menus=1;
    }
}

void menu_interface_both_zoom_equals(MENU_ITEM_PARAMETERS)
{
    screen_keep_both_zoom_equals.v ^=1;

    //Realmente lo que sucede es que en X11 se define esa proporcion al inicio del driver, y por tanto,
    //si se cambia este setting, se deberia reiniciar el driver, y no lo veo necesario
    //Mejor aviso al usuario y quien quiera cambiarlo mediante redimensionado usando el raton, que reinicie ZEsarUX
    //Sin reiniciar, cambiando desde el menu los settings de zoom_x y zoom_y si que deja, lo que no deja sin reiniciar
    //es cambiarlo usando el raton
    menu_warn_message("Some video drivers require that you restart ZEsarUX in order for this setting to take effect, like X11");
}

void menu_setting_quickexit(MENU_ITEM_PARAMETERS)
{
    quickexit.v ^=1;
}

void menu_cpu_speed(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Emulator Speed (%)",&porcentaje_velocidad_emulador,5,+25,1,9999,0);


    set_emulator_speed();

}


void menu_general_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_window_settings;
        menu_item item_seleccionado;
        int retorno_menu;
        do {

        menu_add_item_menu_inicial(&array_menu_window_settings,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        char idioma[32];
        strcpy(idioma,"Default");
        if (gui_language==GUI_LANGUAGE_SPANISH) strcpy(idioma,"Español");
        if (gui_language==GUI_LANGUAGE_CATALAN) strcpy(idioma,"Català");

           menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_language,NULL,
            "~~Language","~~Lenguaje","~~Llenguatge");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"    ");
        menu_add_item_menu_sufijo_format(array_menu_window_settings," [%s]",idioma);
        menu_add_item_menu_shortcut(array_menu_window_settings,'l');




        char string_online_download_path[16];
        menu_tape_settings_trunc_name(online_download_path,string_online_download_path,16);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_change_online_download_path,NULL,
        "Online Download Path","Ruta descargas online","Ruta descàrregues online");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"    ");
        menu_add_item_menu_sufijo_format(array_menu_window_settings," [%s]",string_online_download_path);
        menu_add_item_menu_tooltip(array_menu_window_settings,"Where to download files from the speccy and zx81 online browser");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Where to download files from the speccy and zx81 online browser. If not set, they are download to a temporary folder");



        menu_add_item_menu_separator(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_enable_index_search,NULL,
        "Search indexing","Indice de búsqueda","Index de recerca");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(index_menu_enabled.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Enable search feature");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Enable search feature");

        if (index_menu_enabled.v) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_reset_index_search,NULL,
            "    Reset search index","    Reset índice búsqueda","    Reset índex recerca");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
            menu_add_item_menu_se_cerrara(array_menu_window_settings);
            menu_add_item_menu_genera_ventana(array_menu_window_settings);
            menu_add_item_menu_tooltip(array_menu_window_settings,"Reset index of the search feature");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Reset index of the search feature");

            //El escaneo completo es incompatible con la manera antigua de gestionar ESC / flecha izquierda
            if (menu_old_behaviour_close_menus.v==0) {
                menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_full_index_search,NULL,
                "    Full index scan","    Completo escaneo índice búsqueda","    Complet escaneig índex recerca");
                menu_add_item_menu_es_avanzado(array_menu_window_settings);
                menu_add_item_menu_se_cerrara(array_menu_window_settings);
                menu_add_item_menu_genera_ventana(array_menu_window_settings);
                menu_add_item_menu_tooltip(array_menu_window_settings,"Run a Full scan search index");
                menu_add_item_menu_ayuda(array_menu_window_settings,"Run a Full scan search index");
            }
        }

      menu_add_item_menu_separator(array_menu_window_settings);


        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_cpu_speed,NULL,
            "Emulator Speed","Velocidad Emulador","Velocitat Emulador");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"    ");
        menu_add_item_menu_sufijo_format(array_menu_window_settings," [%3d%%]",porcentaje_velocidad_emulador);
        //menu_add_item_menu_shortcut(array_menu_hardware_settings,'d');
        menu_add_item_menu_tooltip(array_menu_window_settings,"Change the emulator Speed");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Changes all the emulator speed by setting a different interval between display frames. "
        "Also changes audio frequency");


        menu_add_item_menu_separator(array_menu_window_settings);


           menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_logo_type,NULL,
            "ZEsarUX logo","ZEsarUX logo","ZEsarUX logo");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"    ");
        menu_add_item_menu_sufijo_format(array_menu_window_settings," [%s]",(xanniversary_logo.v ? "X Anniversary" : "Normal"));

           menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_welcome_message,NULL,
            "Welcome logo and message","Logo bienvenida y mensaje","Logo benvinguda i missatge");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(opcion_no_welcome_message.v ? ' ' : 'X'));
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        if (opcion_no_welcome_message.v==0) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_fast_welcome_message,NULL,
                "Fast welcome logo & message","Logo bienvenida y mensaje rápido","Logo benvinguda i missatge ràpid");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c]  ",(opcion_fast_welcome_message.v ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
        }


        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_setting_quickexit,NULL,
            "Quick exit","Salida rápida","Sortida ràpida");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(quickexit.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_window_settings,"Exit emulator quickly: no yes/no confirmation and no fadeout");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Exit emulator quickly: no yes/no confirmation and no fadeout");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);


        menu_add_item_menu_separator(array_menu_window_settings);

        menu_add_ESC_item(array_menu_window_settings);

        //retorno_menu=menu_dibuja_menu_no_title_lang(&window_settings_opcion_seleccionada,&item_seleccionado,array_menu_window_settings,"ZEsarUX Window Settings" );
        retorno_menu=menu_dibuja_menu(&window_settings_opcion_seleccionada,&item_seleccionado,array_menu_window_settings,
            "General Settings","Opciones Generales","Opcions Generals" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_interface_red(MENU_ITEM_PARAMETERS)
{
    screen_gray_mode ^= 4;
    menu_interface_rgb_inverse_common();
}

void menu_interface_green(MENU_ITEM_PARAMETERS)
{
        screen_gray_mode ^= 2;
    menu_interface_rgb_inverse_common();
}

void menu_interface_blue(MENU_ITEM_PARAMETERS)
{
        screen_gray_mode ^= 1;
    menu_interface_rgb_inverse_common();
}

void menu_interface_inverse_video(MENU_ITEM_PARAMETERS)
{
        inverse_video.v ^= 1;
    menu_interface_rgb_inverse_common();
}

void menu_interface_real_1648_palette(MENU_ITEM_PARAMETERS)
{
    spectrum_1648_use_real_palette.v ^=1;
    //screen_set_spectrum_palette_offset();
    menu_interface_rgb_inverse_common();
}

void menu_interface_visionql_palette(MENU_ITEM_PARAMETERS)
{
    ql_use_visionql_color_palette ^=1;
    menu_interface_rgb_inverse_common();
}

void menu_interface_video_dither_mode(MENU_ITEM_PARAMETERS)
{
    video_dither_mode.v ^=1;

    set_putpixel_zoom();

}

void menu_interface_screen_rgb_8bit(MENU_ITEM_PARAMETERS)
{
    screen_rgb_8bit ^=1;
}

void menu_colour_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_colour_settings;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        menu_add_item_menu_inicial_format(&array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_red,NULL,"[%c] ~~Red display",(screen_gray_mode & 4 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_colour_settings,'r');

        menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_green,NULL,"[%c] ~~Green display",(screen_gray_mode & 2 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_colour_settings,'g');

        menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_blue,NULL,"[%c] ~~Blue display",(screen_gray_mode & 1 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_colour_settings,'b');

        menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_inverse_video,NULL,"[%c] ~~Inverse colours",(inverse_video.v==1 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_colour_settings,'i');
        menu_add_item_menu_tooltip(array_menu_colour_settings,"Inverse Color Palette");
        menu_add_item_menu_ayuda(array_menu_colour_settings,"Inverses all the colours used on the emulator, including menu");

        menu_add_item_menu_en_es_ca(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_screen_rgb_8bit,NULL,
            "8 bit color","Color 8 bit","Color 8 bit");
        menu_add_item_menu_prefijo_format(array_menu_colour_settings,"[%c] ",(screen_rgb_8bit ? 'X' : ' ' ) );
        menu_add_item_menu_tooltip(array_menu_colour_settings,"Draw colours using RGB 8 bit");
        menu_add_item_menu_ayuda(array_menu_colour_settings,"Draw colours using RGB 8 bit, but the internal palette still uses RGB 24 bit, it's just pixel colors are drawn using 8 bit");


        menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_video_dither_mode,NULL,"[%c] ~~Dithering",(video_dither_mode.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_colour_settings,'d');
        menu_add_item_menu_tooltip(array_menu_colour_settings,"Only black and white colors with dithering, best results with zoom >=2");
        menu_add_item_menu_ayuda(array_menu_colour_settings,"Only black and white colors with dithering, best results with zoom >=2. If realvideo setting off, the dither effect is not applied to border");

        if (MACHINE_IS_SPECTRUM_16 || MACHINE_IS_SPECTRUM_48) {
            menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_real_1648_palette,NULL,"[%c] R~~eal palette",(spectrum_1648_use_real_palette.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_colour_settings,'e');
            menu_add_item_menu_tooltip(array_menu_colour_settings,"Use real Spectrum 16/48/+ colour palette");
            menu_add_item_menu_ayuda(array_menu_colour_settings,"Use real Spectrum 16/48/+ colour palette. "
                "In fact, this palette is the same as a Spectrum issue 3, and almost the same as issue 1 and 2");
        }

        if (MACHINE_IS_QL) {
            menu_add_item_menu_format(array_menu_colour_settings,MENU_OPCION_NORMAL,menu_interface_visionql_palette,NULL,"[%c] Vision-QL palette",
                (ql_use_visionql_color_palette ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_colour_settings,"Use Vision-QL color palette");
            menu_add_item_menu_ayuda(array_menu_colour_settings,"Use Vision-QL color palette. Vision-QL was the official monitor for the Sinclair QL. "
                "This is a colourimetric approximation based on measured P22 phosphor characteristics from a contemporary CRT; "
                "P22 is a common colour CRT phosphor type, used here as a Vision-QL approximation.");
        }

        menu_add_item_menu_separator(array_menu_colour_settings);
        menu_add_ESC_item(array_menu_colour_settings);

        menu_add_item_menu_index_full_path(array_menu_colour_settings,
            "Main Menu-> Settings-> Main Window-> Colour Settings",
            "Menú Principal-> Opciones-> Ventana Principal-> Opciones de colores",
            "Menú Principal-> Opcions-> Finestra Principal-> Opcions de colors");

        retorno_menu=menu_dibuja_menu(&colour_settings_opcion_seleccionada,&item_seleccionado,array_menu_colour_settings,
                "Colour Settings","Opciones de colores","Opcions de colors");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);
            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_general_settings_disable_fullscreen_on_exit_zesarux(MENU_ITEM_PARAMETERS)
{
    disable_fullscreen_on_exit_zesarux ^=1;
}



//Para poder reasignar el cursor al mover efectos arriba o abajo
int menu_main_window_special_effects_mover_cursor=0;
int menu_main_window_special_effects_mover_cursor_linea=0;

void menu_main_window_special_effects_change_move_up(MENU_ITEM_PARAMETERS)
{


    //printf("Mover arriba. valor_opcion %d\n",valor_opcion);

    int enabled_current=screen_effect_applied_list[valor_opcion].enabled;
    int type_current=screen_effect_applied_list[valor_opcion].type;

    screen_effect_applied_list[valor_opcion].type=screen_effect_applied_list[valor_opcion-1].type;
    screen_effect_applied_list[valor_opcion].enabled=screen_effect_applied_list[valor_opcion-1].enabled;

    screen_effect_applied_list[valor_opcion-1].type=type_current;
    screen_effect_applied_list[valor_opcion-1].enabled=enabled_current;

    menu_main_window_special_effects_mover_cursor=1;
    menu_main_window_special_effects_mover_cursor_linea=valor_opcion-1;
}

void menu_main_window_special_effects_change_move_down(MENU_ITEM_PARAMETERS)
{
    int enabled_current=screen_effect_applied_list[valor_opcion].enabled;
    int type_current=screen_effect_applied_list[valor_opcion].type;

    screen_effect_applied_list[valor_opcion].type=screen_effect_applied_list[valor_opcion+1].type;
    screen_effect_applied_list[valor_opcion].enabled=screen_effect_applied_list[valor_opcion+1].enabled;

    screen_effect_applied_list[valor_opcion+1].type=type_current;
    screen_effect_applied_list[valor_opcion+1].enabled=enabled_current;

    menu_main_window_special_effects_mover_cursor=1;
    menu_main_window_special_effects_mover_cursor_linea=valor_opcion+1;
}

void menu_main_window_special_effects_change_insert_effect(MENU_ITEM_PARAMETERS)
{

    int i;

    for (i=MAX_SCREEN_LIST_EFFECTS-1;i>valor_opcion;i--) {
        screen_effect_applied_list[i].type=screen_effect_applied_list[i-1].type;
        screen_effect_applied_list[i].enabled=screen_effect_applied_list[i-1].enabled;
    }

    screen_effect_applied_list[i].type=SCREEN_EFFECT_TYPE_NONE;
    screen_effect_applied_list[i].enabled=0;

}

void menu_main_window_special_effects_change_delete_effect(MENU_ITEM_PARAMETERS)
{

    int i;

    for (i=valor_opcion;i<MAX_SCREEN_LIST_EFFECTS-1;i++) {
        screen_effect_applied_list[i].type=screen_effect_applied_list[i+1].type;
        screen_effect_applied_list[i].enabled=screen_effect_applied_list[i+1].enabled;
    }

    screen_effect_applied_list[i].type=SCREEN_EFFECT_TYPE_NONE;
    screen_effect_applied_list[i].enabled=0;

}

void menu_main_window_special_effects_change_enable(MENU_ITEM_PARAMETERS)
{
    screen_effect_applied_list[valor_opcion].enabled ^=1;
}


int menu_main_window_special_effects_change_type_dynamic_indice_efecto=0;

//Aqui entra al pasar el cursor por los efectos
void menu_main_window_special_effects_change_type_dynamic(struct s_menu_item *item_seleccionado)
{

    //Que indice de efecto cambiamos llega indirectamente por menu_main_window_special_effects_change_type_dynamic_indice_efecto

    screen_effect_applied_list[menu_main_window_special_effects_change_type_dynamic_indice_efecto].type=SCREEN_EFFECT_TYPE_NONE+item_seleccionado->valor_opcion;

    //Y desactivarlo si es efecto none
    if (screen_effect_applied_list[menu_main_window_special_effects_change_type_dynamic_indice_efecto].type==SCREEN_EFFECT_TYPE_NONE) {
        screen_effect_applied_list[menu_main_window_special_effects_change_type_dynamic_indice_efecto].enabled=0;
    }
    else {
        screen_effect_applied_list[menu_main_window_special_effects_change_type_dynamic_indice_efecto].enabled=1;
    }
}

void menu_main_window_special_effects_change_type(MENU_ITEM_PARAMETERS)
{
    int indice_efecto_seleccionado=valor_opcion;

    menu_main_window_special_effects_change_type_dynamic_indice_efecto=indice_efecto_seleccionado;

    enum enum_screen_effect_types efecto_inicial=screen_effect_applied_list[indice_efecto_seleccionado].type;

    int opcion_seleccionada=0;

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    //Seleccionar una opcion y salir


    menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_UNASSIGNED,NULL,NULL,"");

    int i;
    for (i=0;i<MAX_SCREEN_EFFECTS;i++) {

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,
            NULL,NULL,screen_effect_get_name_translation(SCREEN_EFFECT_TYPE_NONE+i));

        menu_add_item_menu_valor_opcion(array_menu_common,i);
        //Se cambia dinamicamente el efecto
        menu_add_item_menu_seleccionado(array_menu_common,menu_main_window_special_effects_change_type_dynamic);

        if (screen_effect_applied_list[indice_efecto_seleccionado].type==(enum enum_screen_effect_types)SCREEN_EFFECT_TYPE_NONE+i) opcion_seleccionada=i;
    }


    menu_add_item_menu_separator(array_menu_common);

    menu_add_ESC_item(array_menu_common);


    retorno_menu=menu_dibuja_menu_dialogo(&opcion_seleccionada,&item_seleccionado,array_menu_common,
        "Change type","Cambia tipo","Canvia tipus" );


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
        screen_effect_applied_list[indice_efecto_seleccionado].type=SCREEN_EFFECT_TYPE_NONE+item_seleccionado.valor_opcion;

        //Y activarlo siempre que no sea efecto none. Esto agiliza el proceso y quita un paso al usuario: si cambia el tipo asumo que también quiere activarlo
        if (screen_effect_applied_list[indice_efecto_seleccionado].type!=SCREEN_EFFECT_TYPE_NONE) {
            screen_effect_applied_list[indice_efecto_seleccionado].enabled=1;
        }
    }

    //Si se sale con ESC, dejar el efecto anterior
    else {
        screen_effect_applied_list[indice_efecto_seleccionado].type=efecto_inicial;
    }

}

int menu_main_window_special_effects_cond_false(void)
{
    return 0;
}

void menu_main_window_special_effects_change(MENU_ITEM_PARAMETERS)
{
    int efecto_seleccionado=valor_opcion;


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    //Seleccionar una opcion y salir




    menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_type,NULL,
    "Change Type","Cambiar Tipo","Canviar Tipus");
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);
    menu_add_item_menu_genera_ventana(array_menu_common);


    if (screen_effect_applied_list[efecto_seleccionado].enabled==0) {
        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_enable,NULL,
        "Enable","Activar","Activar");
    }
    else {
        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_enable,NULL,
        "Disable","Desactivar","Desactivar");
    }
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);


    int (*condicion_up)()=NULL;
    if (efecto_seleccionado==0) condicion_up=menu_main_window_special_effects_cond_false;

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_move_up,condicion_up,
    "Move Up","Mover Arriba","Moure Amunt");
    menu_add_item_menu_prefijo_format(array_menu_common,"%c ",zxvision_retorna_caracter_flecha_arriba());
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);


    int (*condicion_down)()=NULL;
    if (efecto_seleccionado==MAX_SCREEN_LIST_EFFECTS-1) condicion_down=menu_main_window_special_effects_cond_false;

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_move_down,condicion_down,
    "Move Down","Mover Abajo","Moure Avall");
    menu_add_item_menu_prefijo_format(array_menu_common,"%c ",zxvision_retorna_caracter_flecha_abajo());
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);


    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_insert_effect,NULL,
    "Insert effect","Insertar efecto","Insertar efecte");
    menu_add_item_menu_prefijo(array_menu_common,"+ ");
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_change_delete_effect,NULL,
    "Delete effect","Borrar efecto","Borrar efecte");
    menu_add_item_menu_prefijo(array_menu_common,"- ");
    menu_add_item_menu_valor_opcion(array_menu_common,efecto_seleccionado);

    menu_add_item_menu_separator(array_menu_common);

    menu_add_ESC_item(array_menu_common);



    retorno_menu=menu_dibuja_menu_dialogo(&main_window_special_effects_change,&item_seleccionado,array_menu_common,
        "Change","Cambia","Canvia" );


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
        //llamamos por valor de funcion
        if (item_seleccionado.menu_funcion!=NULL) {
            //printf ("actuamos por funcion\n");
            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            //Si este menu lo definimos como un menu tabulado,
            //si hay alguna accion disparada en la que se haya pulsado ESC,
            //no queremos que cierre este menu
            //salir_todos_menus=0;

        }
    }


}

void menu_interface_special_effects_fisheye_factor(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_fisheye_change_factor();
}

void menu_interface_special_effects_fisheye_follow_music(MENU_ITEM_PARAMETERS)
{
    if (screen_special_effects_fisheye_follow_music_channel=='A') screen_special_effects_fisheye_follow_music_channel='B';
    else if (screen_special_effects_fisheye_follow_music_channel=='B') screen_special_effects_fisheye_follow_music_channel='C';
    else if (screen_special_effects_fisheye_follow_music_channel=='C') screen_special_effects_fisheye_follow_music_channel=0;
    else screen_special_effects_fisheye_follow_music_channel='A';
}


void menu_interface_special_effects_pixelate_size(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_pixelate_size +=2;
    //if (screen_rainbow_effect_pixelate_size>SCREEN_EFFECT_PIXELATE_MAX_SIZE) screen_rainbow_effect_pixelate_size=2;

    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_pixelate_size,3,+1,2,SCREEN_EFFECT_PIXELATE_MAX_SIZE,0,SCREEN_FX_PIXELATE_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_waves2_width(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_improved_waves_intensity++;
    //if (screen_rainbow_effect_improved_waves_intensity>20) screen_rainbow_effect_improved_waves_intensity=2;

    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_improved_waves_intensity,3,+1,2,20,0,SCREEN_FX_WAVES_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_shear_intensity(MENU_ITEM_PARAMETERS)
{
    //if (screen_rainbow_effect_shear_intensity<20) screen_rainbow_effect_shear_intensity++;
    //else screen_rainbow_effect_shear_intensity +=2;

    //if (screen_rainbow_effect_shear_intensity>49) screen_rainbow_effect_shear_intensity=1;

    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_shear_intensity,3,+1,1,49,0,SCREEN_FX_SHEAR_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_scroll_horizontal_offset(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Offset Horizontal",&screen_rainbow_effect_scroll_horizontal_offset,5,+1,-999,+999,0,SCREEN_FX_SCROLL_HORIZONTAL_DEFAULT_OFFSET);
}

void menu_interface_special_effects_scroll_vertical_offset(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Offset Vertical",&screen_rainbow_effect_scroll_vertical_offset,5,+1,-999,+999,0,SCREEN_FX_SCROLL_VERTICAL_DEFAULT_OFFSET);
}

void menu_interface_special_effects_rotate_grados(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Degrees",&screen_rainbow_effect_rotate_grados,4,+1,0,359,0,SCREEN_FX_ROTATE_DEFAULT_ANGLE);
}

void menu_interface_special_effects_contrast_factor(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_contrast_intensity+=25;
    //if (screen_rainbow_effect_contrast_intensity>1000) screen_rainbow_effect_contrast_intensity=0;

    menu_ventana_scanf_numero_enhanced_default_dynamic("Contrast",&screen_rainbow_effect_contrast_intensity,5,+25,0,1000,0,SCREEN_FX_CONTRAST_DEFAULT_INTENSITY);


}

void menu_interface_special_effects_brightness_factor(MENU_ITEM_PARAMETERS)
{
    if (screen_rainbow_effect_brightness_intensity<500) {
        screen_rainbow_effect_brightness_intensity+=10;
    }
    //if (screen_rainbow_effect_brightness_intensity>500) screen_rainbow_effect_brightness_intensity=0;
    else if (screen_rainbow_effect_brightness_intensity<5000){
        screen_rainbow_effect_brightness_intensity+=100;
    }

    else screen_rainbow_effect_brightness_intensity+=500;

    if (screen_rainbow_effect_brightness_intensity>256*100) screen_rainbow_effect_brightness_intensity=0;
}

void menu_interface_special_effects_decolorize_percent(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Color Percent",&screen_rainbow_effect_decolorize_intensity,4,+1,0,100,0,SCREEN_FX_DECOLORIZE_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_shaderborder_zoom_leftright(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_shaderborder_factor_zoom_leftright *=2;
    if (screen_rainbow_effect_shaderborder_factor_zoom_leftright>8000) screen_rainbow_effect_shaderborder_factor_zoom_leftright=125;
}

void menu_interface_special_effects_shaderborder_zoom_updown(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_shaderborder_factor_zoom_updown *=2;
    if (screen_rainbow_effect_shaderborder_factor_zoom_updown>8000) screen_rainbow_effect_shaderborder_factor_zoom_updown=125;
}

void menu_interface_special_effects_shaderborder_blur_intensity_leftright(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_shaderborder_blur_intensity_leftright++;
    //if (screen_rainbow_effect_shaderborder_blur_intensity_leftright>16) screen_rainbow_effect_shaderborder_blur_intensity_leftright=1;
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_shaderborder_blur_intensity_leftright,3,+1,1,16,0,4);
}

void menu_interface_special_effects_interferences_intensity(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_interferences_intensity,6,+1,0,SCREEN_FX_INTERFERENCES_MAX_INTENSITY,0,SCREEN_FX_INTERFERENCES_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_shaderborder_blur_intensity_updown(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_shaderborder_blur_intensity_updown++;
    //if (screen_rainbow_effect_shaderborder_blur_intensity_updown>16) screen_rainbow_effect_shaderborder_blur_intensity_updown=1;
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_shaderborder_blur_intensity_updown,3,+1,1,16,0,4);
}

void menu_interface_special_effects_blur_intensity(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_blur_intensity++;
    //if (screen_rainbow_effect_blur_intensity>16) screen_rainbow_effect_blur_intensity=1;
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_blur_intensity,3,+1,1,16,0,SCREEN_FX_BLUR_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_persistence_total_frames(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_persistence_total_frames++;
    //if (screen_rainbow_effect_persistence_total_frames>SCREEN_RAINBOW_EFFECT_PERSISTENCE_MAX_FRAMES) screen_rainbow_effect_persistence_total_frames=3;
    menu_ventana_scanf_numero_enhanced_default_dynamic("Frames",&screen_rainbow_effect_persistence_total_frames,3,+1,3,SCREEN_RAINBOW_EFFECT_PERSISTENCE_MAX_FRAMES,0,SCREEN_FX_PERSISTENCE_DEFAULT_FRAMES);
}

void menu_interface_special_effects_attraction_force(MENU_ITEM_PARAMETERS)
{
    //screen_rainbow_effect_attraction_intensity++;
    //if (screen_rainbow_effect_attraction_intensity>20) screen_rainbow_effect_attraction_intensity=1;

    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_attraction_intensity,3,+1,1,20,0,SCREEN_FX_ATTRACTION_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_sphere_intensity(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_sphere_intensity,3,+1,1,20,0,SCREEN_FX_SPHERE_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_fire_intensity(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_fire_intensity,3,+1,1,40,0,SCREEN_FX_FIRE_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_attraction_atrac_repulse(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_attraction_atrac_repulse *=-1;
}

void menu_interface_special_effects_shaderborder_top_border_size(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Top Border Heigth",&screen_rainbow_effect_shaderborder_alto_border_superior,5,+1,1,200,0,TOP_BORDER_NO_ZOOM);
}

void menu_interface_special_effects_shaderborder_bottom_border_size(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Bottom Border Heigth",&screen_rainbow_effect_shaderborder_alto_border_inferior,5,+1,1,200,0,BOTTOM_BORDER_NO_ZOOM);
}

void menu_interface_special_effects_shaderborder_left_border_size(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Left Border Width",&screen_rainbow_effect_shaderborder_ancho_borde_izquierdo,5,+1,1,200,0,LEFT_BORDER_NO_ZOOM);
}
void menu_interface_special_effects_shaderborder_right_border_size(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Right Border Width",&screen_rainbow_effect_shaderborder_ancho_borde_derecho,5,+1,1,200,0,RIGHT_BORDER_NO_ZOOM);
}

void menu_interface_special_effects_shaderborder_display_height(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Display Height",&screen_rainbow_effect_shaderborder_alto_pantalla,5,+1,1,1000,0,192);
}

void menu_interface_special_effects_shaderborder_display_width(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Display Width",&screen_rainbow_effect_shaderborder_ancho_pantalla,5,+1,1,1000,0,256);
}

void menu_interface_special_effects_zoom_factor(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_zoom_factor+=2;
    if (screen_rainbow_effect_zoom_factor>SCREEN_FX_ZOOM_MAX_FACTOR) screen_rainbow_effect_zoom_factor=SCREEN_FX_ZOOM_DEFAULT_FACTOR;
}

void menu_interface_special_effects_mix_from_buffer_percentaje(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Layer percentage",&screen_rainbow_effect_mix_from_buffer_percentage_buffer_layer,3,+1,1,99,0,SCREEN_FX_MIX_FROM_BUFFER_DEFAULT_PERCENTAGE);
}

void menu_interface_special_effects_load_bmp(MENU_ITEM_PARAMETERS)
{

    char *filtros[2];

    filtros[0]="bmp";
    filtros[1]=0;


    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de cinta
    //si no hay directorio, vamos a rutas predefinidas
    if (screen_rainbow_effect_load_bmp_file_path[0]==0) menu_chdir_sharedfiles();

    else {
        char directorio[PATH_MAX];
        util_get_dir(screen_rainbow_effect_load_bmp_file_path,directorio);
        //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

        //cambiamos a ese directorio, siempre que no sea nulo
        if (directorio[0]!=0) {
            debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
            zvfs_chdir(directorio);
        }
    }

    menu_filesel("Select file",filtros,screen_rainbow_effect_load_bmp_file_path);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);

    screen_rainbow_effect_load_bmp_free_image();


}

void menu_interface_special_effects_vsync_intensity(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Intensity",&screen_rainbow_effect_vsync_brillo_intensidad,4,+1,SCREEN_FX_VSYNC_MIN_INTENSITY,SCREEN_FX_VSYNC_MAX_INTENSITY,0,SCREEN_FX_VSYNC_DEFAULT_INTENSITY);
}

void menu_interface_special_effects_vsync_speed(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Speed",&screen_rainbow_effect_vsync_y_velocidad,4,+1,SCREEN_FX_VSYNC_MIN_SPEED,SCREEN_FX_VSYNC_MAX_SPEED,0,SCREEN_FX_VSYNC_DEFAULT_SPEED);
}


void menu_interface_special_effects_load_bmp_transparent_color(MENU_ITEM_PARAMETERS)
{

    menu_ventana_scanf_numero_enhanced_default_dynamic("Transparent color",&screen_rainbow_effect_load_bmp_file_path_transparent_color,4,+1,-1,255,0,0);

}

void screen_rainbow_effect_load_bmp_enable_transparent_rectangle_x(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("X",&screen_rainbow_effect_load_bmp_transparent_rectangle_x,5,+1,0,9999,0,0);
}

void screen_rainbow_effect_load_bmp_enable_transparent_rectangle_y(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Y",&screen_rainbow_effect_load_bmp_transparent_rectangle_y,5,+1,0,9999,0,0);
}

void screen_rainbow_effect_load_bmp_enable_transparent_rectangle_width(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Width",&screen_rainbow_effect_load_bmp_transparent_rectangle_width,5,+1,0,9999,0,0);
}

void screen_rainbow_effect_load_bmp_enable_transparent_rectangle_height(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Height",&screen_rainbow_effect_load_bmp_transparent_rectangle_height,5,+1,0,9999,0,0);
}

void menu_main_window_special_effects_enable_disable(MENU_ITEM_PARAMETERS)
{

    if (screen_special_effects_enabled.v) {
        screen_fx_disable();
    }
    else {
        screen_fx_enable();
    }
}

void menu_interface_special_effects_mix_from_buffer_type(MENU_ITEM_PARAMETERS)
{
    screen_rainbow_effect_mix_from_buffer_tipo++;
    if (screen_rainbow_effect_mix_from_buffer_tipo>=SCREEN_FX_MIX_FROM_BUFFER_TOTAL_TYPES) screen_rainbow_effect_mix_from_buffer_tipo=0;
}

void menu_main_window_special_effects_remove(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Remove all effects")) {
        init_screen_effects_table();
    }
}

void menu_main_window_special_effects_insert_all(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Insert all effects")) {
        screen_effects_table_insert_all();
    }
}

void menu_fx_group_anaglyph(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Insert Anaglyph")) {
        init_screen_effects_table();

        screen_effects_table_insert_anaglyph();
    }
}

void menu_fx_group_nagra_enc_dec(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Nagra encode+decode")) {
        init_screen_effects_table();

        screen_effects_table_insert_nagra_enc_dec();
    }
}

void menu_fx_group_picture_in_picture(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Picture in Picture")) {
        init_screen_effects_table();

        screen_effects_table_insert_picture_in_picture();
    }
}

void menu_fx_group_old_crt(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Old CRT")) {
        init_screen_effects_table();

        screen_effects_table_insert_old_crt();
    }
}

void menu_fx_group_my_old_crt(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("My Old CRT")) {
        init_screen_effects_table();

        screen_effects_table_insert_my_old_crt();
    }
}

void menu_main_window_special_effects_group(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_fx_group_anaglyph,NULL,"Anaglyph","Anaglifo","Anaglif");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_fx_group_nagra_enc_dec,NULL,"Nagra encode+decode","Nagra encode+decode","Nagra encode+decode");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_fx_group_picture_in_picture,NULL,"Picture in Picture","Imagen en Imagen","Imatge en Imatge");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_fx_group_old_crt,NULL,"Old CRT","Vieja CRT","Vella CRT");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_fx_group_my_old_crt,NULL,"My Old CRT","Mi Vieja CRT","La meva vella CRT");

        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        /*menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Main Window-> Emulated Display FX-> Insert effects group",
            "Menú Principal-> Opciones-> Ventana Principal-> FX de Pantalla Emulada-> Insertar grupo de efectos",
            "Menú Principal-> Opcions-> Finestra Principal-> FX de Pantalla Emulada-> Insertar grups d'efectes");*/

        retorno_menu=menu_dibuja_menu_dialogo(&main_window_special_effects_group_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Insert effects group","Insertar grupo de efectos","Insertar grups d'efectes" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_main_window_special_effects(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_enable_disable,NULL,
            "Enable F~~X","Activar F~~X","Activar F~~X");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(screen_special_effects_enabled.v ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_common,'x');
        menu_add_item_menu_tooltip(array_menu_common,"Effects are applied in order, starting from top to bottom");
        menu_add_item_menu_ayuda(array_menu_common,"Effects are applied in order, starting from top to bottom");

        if (screen_special_effects_enabled.v) {

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_remove,NULL,
                "Remove all effects","Borrar todos los efectos","Borrar tots els efectes");
            menu_add_item_menu_prefijo(array_menu_common,"    ");

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_insert_all,NULL,
                "Insert all effects","Insertar todos los efectos","Insertar tots els efectes");
            menu_add_item_menu_prefijo(array_menu_common,"    ");

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_main_window_special_effects_group,NULL,
                "Insert effects group","Insertar grupo de efectos","Insertar grups d'efectes");
            menu_add_item_menu_prefijo(array_menu_common,"    ");
            //menu_add_item_menu_tiene_submenu(array_menu_common);
            menu_add_item_menu_genera_ventana(array_menu_common);
            menu_add_item_menu_se_cerrara(array_menu_common);

            menu_add_item_menu_separator(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Effects ---","--- Efectos ---","--- Efectes ---");

            int i;

            for (i=0;i<MAX_SCREEN_LIST_EFFECTS;i++) {
                int enabled=screen_effect_applied_list[i].enabled;
                enum enum_screen_effect_types type=screen_effect_applied_list[i].type;

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,
                    menu_main_window_special_effects_change,NULL,screen_effect_get_name_translation(type));
                menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",
                    (enabled ? 'X' : ' ' ));
                menu_add_item_menu_tooltip(array_menu_common,"Effects are applied in order, starting from top to bottom");
                menu_add_item_menu_ayuda(array_menu_common,"Effects are applied in order, starting from top to bottom");
                menu_add_item_menu_valor_opcion(array_menu_common,i);
                menu_add_item_menu_genera_ventana(array_menu_common);

                if (menu_main_window_special_effects_mover_cursor && menu_main_window_special_effects_mover_cursor_linea==i) {
                    menu_main_window_special_effects_mover_cursor=0; //para que no coincida con nada
                    main_window_special_effects_opcion_seleccionada=menu_item_get_linea_actual(array_menu_common);
                    //printf("establecido cursor a %d\n",menu_item_get_linea_actual(array_menu_common));
                }


                if (type==SCREEN_EFFECT_TYPE_REDUCE && enabled) {

                    char string_reduce[10];
                    //if (screen_reduction_factor==SCREEN_REDUCE_NONE) strcpy (string_reduce," ");
                    if (screen_reduction_factor==SCREEN_REDUCE_075) strcpy (string_reduce,"0.75");
                    else if (screen_reduction_factor==SCREEN_REDUCE_050) strcpy (string_reduce,"0.50");
                    else strcpy (string_reduce,"0.25");


                    menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,
                        menu_window_settings_reduce_075,NULL," [%s] Factor reduction",string_reduce);
                    //menu_add_item_menu_shortcut(array_menu_common,'e');
                    menu_add_item_menu_tooltip(array_menu_common,"Reduce machine display output by 0.75, 0.5 or 0.25");
                    menu_add_item_menu_ayuda(array_menu_common,"Reduce machine display output by 0.75, 0.5 or 0.25. Enables realvideo. Reduce to 0.75 was used on a large bulb display for the RunZX 2018 event");
                    menu_add_item_menu_es_avanzado(array_menu_common);



                    menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_window_settings_reduce_075_050_antialias,NULL," [%c]  Antialias",(screen_reduce_antialias.v ? 'X' : ' ') );
                    menu_add_item_menu_tooltip(array_menu_common,"Antialias is only applied to the standard 16 Spectrum colors");
                    menu_add_item_menu_ayuda(array_menu_common,"Antialias is only applied to the standard 16 Spectrum colors");
                    menu_add_item_menu_es_avanzado(array_menu_common);



                }

                if (type==SCREEN_EFFECT_TYPE_WAVES && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow mouse","Seguir ratón","Seguir ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_improved_waves_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_improved_waves_follow_mouse);

                    if (screen_rainbow_effect_improved_waves_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_waves2_width,NULL,
                            "Wave width","Ancho Olas","Ample Ones");
                            menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_improved_waves_intensity);

                    }

                }

                if (type==SCREEN_EFFECT_TYPE_MAGNETIC_FIELD && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_attraction_force,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_attraction_intensity);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_attraction_atrac_repulse,NULL,
                        "Type","Tipo","Força");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%s] ",(screen_rainbow_effect_attraction_atrac_repulse==+1 ? "Attraction" : "Repulsion"));

                }

                if (type==SCREEN_EFFECT_TYPE_SPHERE && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_sphere_intensity,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_sphere_intensity);
                }

                if (type==SCREEN_EFFECT_TYPE_FIRE && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_fire_intensity,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_fire_intensity);
                }

                if (type==SCREEN_EFFECT_TYPE_ZOOM && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_zoom_factor,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d.%d] ",screen_rainbow_effect_zoom_factor/10,screen_rainbow_effect_zoom_factor%10);
                }

                if (type==SCREEN_EFFECT_TYPE_INTERFERENCES && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_interferences_intensity,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_interferences_intensity);
                }

                if (type==SCREEN_EFFECT_TYPE_VSYNC && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_vsync_intensity,NULL,
                        "Intensity","Intensidad","Intensitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_vsync_brillo_intensidad);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_vsync_speed,NULL,
                        "Speed","Velocidad","Velocitat");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_vsync_y_velocidad);
                }

                if (type==SCREEN_EFFECT_TYPE_MIX_FROM_BUFFER && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_mix_from_buffer_type,NULL,
                        "Mix Type","Tipo Mezcla","Tipus Mescla");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%s] ",screen_rainbow_effect_mix_from_buffer_get_string_type(screen_rainbow_effect_mix_from_buffer_tipo) );

                    if (screen_rainbow_effect_mix_from_buffer_tipo==MIX_AVERAGE) {
                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_mix_from_buffer_percentaje,NULL,
                            "Buffer Layer percentage","Porcentaje capa buffer","Percentatge capa buffer");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d %%] ",screen_rainbow_effect_mix_from_buffer_percentage_buffer_layer);
                    }
                }

                if (type==SCREEN_EFFECT_TYPE_LENS && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow mouse","Seguir ratón","Seguir ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_special_effects_fisheye_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_special_effects_fisheye_follow_mouse);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_fisheye_follow_music,NULL,
                        "Follow Music Channel","Seguir Canal Música","Seguir Canal Musica");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_special_effects_fisheye_follow_music_channel ? screen_special_effects_fisheye_follow_music_channel : ' ' ));

                    if (!screen_special_effects_fisheye_follow_music_channel) {
                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                            "Continuous Lens factor","Factor Lente Continuo","Factor Lent Continu");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_special_effects_fisheye_automatic_factor.v ? 'X' : ' ' ));
                        menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_special_effects_fisheye_automatic_factor);
                    }

                    if (screen_special_effects_fisheye_automatic_factor.v==0 && !screen_special_effects_fisheye_follow_music_channel) {
                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_fisheye_factor,NULL,
                            "Lens factor","Factor Lente","Factor Lent");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_fisheye_factor_k);
                    }
                }

                if (type==SCREEN_EFFECT_TYPE_PIXELATE && enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_pixelate_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_pixelate_follow_mouse);

                    if (screen_rainbow_effect_pixelate_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_pixelate_size,NULL,
                            "Intensity","Intensidad","Intensitat");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_pixelate_size);

                    }


                }

                if (type==SCREEN_EFFECT_TYPE_LOAD_BMP && enabled) {
                    char string_bmp_shown[20];
                    menu_tape_settings_trunc_name(screen_rainbow_effect_load_bmp_file_path,string_bmp_shown,20);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_load_bmp,NULL,
                        "BMP File","Archivo BMP","Arxiu BMP");
                    menu_add_item_menu_prefijo_format(array_menu_common,"  [%s] ",string_bmp_shown);
                    menu_add_item_menu_tooltip(array_menu_common,"BMP file should be 256 indexed colours, no compression, 352x304 for speccy");
                    menu_add_item_menu_ayuda(array_menu_common,"BMP file should be 256 indexed colours, no compression, 352x304 for speccy. See folder /extras/media/artwork on ZEsarUX extras for examples");

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_load_bmp_transparent_color,NULL,
                        "Transparent Color","Color Transparente","Color Transparent");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_load_bmp_file_path_transparent_color);
                    menu_add_item_menu_tooltip(array_menu_common,"Set to -1 to not use transparent color");
                    menu_add_item_menu_ayuda(array_menu_common,"Set to -1 to not use transparent color");

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Transparent Rectangle","Rectángulo Transparente","Rectangle Transparent");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_load_bmp_enable_transparent_rectangle.v ? 'X' : ' '));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_load_bmp_enable_transparent_rectangle);

                    if (screen_rainbow_effect_load_bmp_enable_transparent_rectangle.v) {
                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,screen_rainbow_effect_load_bmp_enable_transparent_rectangle_x,NULL,
                            "X","X","X");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_load_bmp_transparent_rectangle_x);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,screen_rainbow_effect_load_bmp_enable_transparent_rectangle_y,NULL,
                            "Y","Y","Y");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_load_bmp_transparent_rectangle_y);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,screen_rainbow_effect_load_bmp_enable_transparent_rectangle_width,NULL,
                            "Width","Ancho","Ample");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_load_bmp_transparent_rectangle_width);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,screen_rainbow_effect_load_bmp_enable_transparent_rectangle_height,NULL,
                            "Height","Alto","Alt");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_load_bmp_transparent_rectangle_height);
                    }



                }

                if (type==SCREEN_EFFECT_TYPE_SHADERBORDER && enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Enable left-right","Activar izq-der","Activar esq-dre");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_shaderborder_leftright_enable.v ? 'X' : ' '));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_shaderborder_leftright_enable);

                    if (screen_rainbow_effect_shaderborder_leftright_enable.v) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_left_border_size,NULL,
                            "Left Border width","Ancho borde izquierdo","Ample vora esquerra");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_ancho_borde_izquierdo);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_right_border_size,NULL,
                            "Right Border width","Ancho borde derecho","Ample vora dreta");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_ancho_borde_derecho);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_zoom_leftright,NULL,
                            "Zoom Factor left-right","Factor Zoom izq-der","Factor Zoom esq-dre");
                        char buffer_zoom[10];
                        if (screen_rainbow_effect_shaderborder_factor_zoom_leftright>=1000) sprintf(buffer_zoom,"%d",screen_rainbow_effect_shaderborder_factor_zoom_leftright/1000);
                        else sprintf(buffer_zoom,"0.%d",screen_rainbow_effect_shaderborder_factor_zoom_leftright);
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%s] ",buffer_zoom);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_blur_intensity_leftright,NULL,
                            "Blur intensity left-right","Intensidad desenfoque izq-der","Intensitat desenfocament esq-dre");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_blur_intensity_leftright);

                    }

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Enable up-down","Activar arr-aba","Activar dalt-ava");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_shaderborder_updown_enable.v ? 'X' : ' '));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_shaderborder_updown_enable);

                    if (screen_rainbow_effect_shaderborder_updown_enable.v) {


                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_top_border_size,NULL,
                            "Top Border Height","Alto borde superior","Alt vora superior");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_alto_border_superior);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_bottom_border_size,NULL,
                            "Bottom Border Height","Alto borde inferior","Alt vora inferior");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_alto_border_inferior);


                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_zoom_updown,NULL,
                            "Zoom Factor up-down","Factor Zoom arr-aba","Factor Zoom dalt-ava");

                        char buffer_zoom[10];
                        if (screen_rainbow_effect_shaderborder_factor_zoom_updown>=1000) sprintf(buffer_zoom,"%d",screen_rainbow_effect_shaderborder_factor_zoom_updown/1000);
                        else sprintf(buffer_zoom,"0.%d",screen_rainbow_effect_shaderborder_factor_zoom_updown);
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%s] ",buffer_zoom);


                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_blur_intensity_updown,NULL,
                            "Blur intensity up-down","Intensidad desenfoque arr-aba","Intensitat desenfocament dalt-ava");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%d] ",screen_rainbow_effect_shaderborder_blur_intensity_updown);

                    }
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_display_width,NULL,
                        "Display width","Ancho pantalla","Ample pantalla");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_shaderborder_ancho_pantalla);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shaderborder_display_height,NULL,
                        "Display height","Alto pantalla","Alt pantalla");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_shaderborder_alto_pantalla);

                }

                if (type==SCREEN_EFFECT_TYPE_BLUR && enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_blur_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_blur_follow_mouse);


                    if (screen_rainbow_effect_blur_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_blur_intensity,NULL,
                            "Blur intensity","Intensidad desenfoque","Intensitat desenfocament");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_blur_intensity);

                    }

                }



                if (type==SCREEN_EFFECT_TYPE_SHEAR && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_shear_intensity_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_shear_intensity_follow_mouse);

                    if (screen_rainbow_effect_shear_intensity_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_shear_intensity,NULL,
                            "Shear intensity","Intensidad cizalla","Intensitat cisallament");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_shear_intensity);

                    }
                }

                if (type==SCREEN_EFFECT_TYPE_SCROLL_HORIZONTAL && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_scroll_horizontal_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_horizontal_follow_mouse);

                    if (screen_rainbow_effect_scroll_horizontal_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_scroll_horizontal_offset,NULL,
                            "Scroll offset","Desplazamiento scroll","Desplaçament scroll");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_scroll_horizontal_offset);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                            "Scroll incremental","Scroll incremental","Scroll incremental");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%c] ",(screen_rainbow_effect_scroll_horizontal_incremental.v ? 'X' : ' ' ));
                        menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_horizontal_incremental);

                    }

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Circular","Circular","Circular");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_scroll_horizontal_circular.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_horizontal_circular);
                }

                if (type==SCREEN_EFFECT_TYPE_SCROLL_VERTICAL && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_scroll_vertical_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_vertical_follow_mouse);

                    if (screen_rainbow_effect_scroll_vertical_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_scroll_vertical_offset,NULL,
                            "Scroll offset","Desplazamiento scroll","Desplaçament scroll");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_scroll_vertical_offset);

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                            "Scroll incremental","Scroll incremental","Scroll incremental");
                        menu_add_item_menu_prefijo_format(array_menu_common,"  [%c] ",(screen_rainbow_effect_scroll_vertical_incremental.v ? 'X' : ' ' ));
                        menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_vertical_incremental);

                    }

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Circular","Circular","Circular");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_scroll_vertical_circular.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_scroll_vertical_circular);
                }

                if (type==SCREEN_EFFECT_TYPE_CONTRAST && enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_contrast_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_contrast_follow_mouse);

                    if (screen_rainbow_effect_contrast_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_contrast_factor,NULL,
                            "Contrast Intensity","Intensidad Contraste","Intensitat Contrast");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_contrast_intensity);

                    }
                }

                if (type==SCREEN_EFFECT_TYPE_BRIGHTNESS && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_brightness_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_brightness_follow_mouse);

                    if (screen_rainbow_effect_brightness_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_brightness_factor,NULL,
                            "Brightness Intensity","Intensidad Brillo","Intensitat Brillantor");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d %%] ",screen_rainbow_effect_brightness_intensity);

                    }
                }

                if (type==SCREEN_EFFECT_TYPE_PERSISTENCE && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_persistence_total_frames,NULL,
                        "Total Frames","Frames Total","Frames Total");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_persistence_total_frames);
                }


                if (type==SCREEN_EFFECT_TYPE_ROTATE && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_rotate_grados,NULL,
                        "Degress","Grados","Graus");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%d] ",screen_rainbow_effect_rotate_grados);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Rotation center follows Mouse","Centro rotación sigue Ratón","Centre rotació segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_rotate_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_rotate_follow_mouse);
                }

                if (type==SCREEN_EFFECT_TYPE_TWIRL && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_remolino_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_remolino_follow_mouse);
                }

                if (type==SCREEN_EFFECT_TYPE_SEPIA && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_sepia_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_sepia_follow_mouse);
                }

                if (type==SCREEN_EFFECT_TYPE_RGB && enabled) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Red","Rojo","Vermell");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_rgb_red.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_rgb_red);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Green","Verde","Verd");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_rgb_green.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_rgb_green);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Blue","Azul","Blau");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_rgb_blue.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_rgb_blue);
                }

                if (type==SCREEN_EFFECT_TYPE_DECOLORIZE && enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        "Follow Mouse","Sigue Ratón","Segueix Ratolí");
                    menu_add_item_menu_prefijo_format(array_menu_common," [%c] ",(screen_rainbow_effect_decolorize_follow_mouse.v ? 'X' : ' ' ));
                    menu_add_item_menu_opcion_conmuta(array_menu_common,&screen_rainbow_effect_decolorize_follow_mouse);

                    if (screen_rainbow_effect_decolorize_follow_mouse.v==0) {

                        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_special_effects_decolorize_percent,NULL,
                            "Color Percent","Porcentaje Color","Percentatge Color");
                        menu_add_item_menu_prefijo_format(array_menu_common," [%d %%] ",screen_rainbow_effect_decolorize_intensity);

                    }

                }


            }

        }

        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);



        /*menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Main Window-> Emulated Display FX",
            "Menú Principal-> Opciones-> Ventana Principal-> FX de Pantalla Emulada",
            "Menú Principal-> Opcions-> Finestra Principal-> FX de Pantalla Emulada");*/

        retorno_menu=menu_dibuja_menu_dialogo(&main_window_special_effects_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Emulated Display FX","FX de Pantalla Emulada","FX de Pantalla Emulada");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_main_window_setting_emulated_display(MENU_ITEM_PARAMETERS)
{
    zxvision_window *ventana_buscada=zxvision_find_window_in_background("emulateddisplay");

    if (ventana_buscada!=NULL) {
        zxvision_window_delete_this_window(ventana_buscada);

        //Esto hacerlo al finalizar porque zxvision_window_delete_this_window no lo hace
        //ventana_video_output_abierta=0;
        //ventana_video_output_activa=0;

    }
    else {
        menu_video_output(0);
    }
}

void menu_main_window_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_window_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_window_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Full Screen ---","--- Pantalla completa ---","--- Pantalla completa ---");

        menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_fullscreen,NULL,"[%c] ~~Full Screen",(ventana_fullscreen ? 'X' : ' ' ) );
        menu_add_item_menu_shortcut(array_menu_window_settings,'f');
        //necesario para que al salir de fullscreen se puedan restaurar correctamente las ventanas
        menu_add_item_menu_se_cerrara(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_disable_on_fullscreen,menu_interface_fullscreen_cond,
            "Show DAVID Desktop in Full Screen","Mostrar DAVID Desktop en pantalla completa","Mostrar DAVID Desktop a pantalla completa");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(zxdesktop_disable_on_full_screen ? ' ' : 'X' ));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Disable DAVID Desktop when going to full screen");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Disable DAVID Desktop when going to full screen. "
            "It will be enabled again going back from full screen. Windows will be closed on full screen if this setting is enabled");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        if (zxdesktop_disable_on_full_screen) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_restore_windows_after_full_screen,menu_interface_fullscreen_cond,
                " Restore windows after leaving Full Screen"," Restaurar ventanas al volver"," Restaurar finestres al tornar");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(zxdesktop_restore_windows_after_full_screen ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_window_settings,"Restore windows after going from full screen");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Restore windows after disabling full screen, when 'Disable on Full Screen' setting is set");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
        }

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_general_settings_disable_border_on_full_screen,menu_interface_fullscreen_cond,
            "Show Border in Full Screen","Mostrar Border en pantalla completa","Mostrar Border a pantalla completa");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(disable_border_on_full_screen ? ' ' : 'X' ));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Disable Border when going to full screen");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Disable Border when going to full screen");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_general_settings_disable_footer_on_full_screen,menu_interface_fullscreen_cond,
            "Show Footer in Full Screen","Mostrar Footer en pantalla completa","Mostrar Footer a pantalla completa");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(disable_footer_on_full_screen ? ' ' : 'X' ));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Disable Footer when going to full screen");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Disable Footer when going to full screen");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_general_settings_disable_fullscreen_on_exit_zesarux,NULL,
            "Disable fullscreen on exit ZEsarUX","Desactivar fullscreen al salir de ZEsarUX","Desactivar fullscreen al sortir de ZEsarUX");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(disable_fullscreen_on_exit_zesarux ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Disable fullscreen on exit ZEsarUX");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Disable fullscreen on exit ZEsarUX, so on the configuration will be saved as full screen disabled");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);


        if (si_complete_video_driver() ) {

            menu_add_item_menu_separator(array_menu_window_settings);

            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                "--- Zoom ---","--- Zoom ---","--- Zoom ---");

            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_both_zoom_equals,NULL,
                "Keep horizontal and vertical zoom equal","Mantener Zoom horizontal y vertical iguales","Mantenir Zoom horitzontal i vertical iguals");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(screen_keep_both_zoom_equals.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_window_settings,"Keep zoom horizontal equal to vertical to have proportional window sizes");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Keep zoom horizontal equal to vertical to have proportional window sizes");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);

            if (screen_keep_both_zoom_equals.v) {
                menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_zoom,menu_interface_zoom_cond,
                    "~~Zoom","~~Zoom","~~Zoom");
                menu_add_item_menu_sufijo_format(array_menu_window_settings," [%d]",zoom_x);
                menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
                //menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_zoom,menu_interface_zoom_cond,"[%d] Window Size ~~Zoom",zoom_x);
                menu_add_item_menu_shortcut(array_menu_window_settings,'z');
                menu_add_item_menu_tooltip(array_menu_window_settings,"Change Window Zoom");
                menu_add_item_menu_ayuda(array_menu_window_settings,"Changes Window Zoom (width and height)");
            }

            else {
                menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_zoom_width,menu_interface_zoom_cond,
                    "Window Size Width Zoom","Zoom Tamaño Ventana Ancho","Zoom Tamany Finestra Ample");
                menu_add_item_menu_sufijo_format(array_menu_window_settings," [%d]",zoom_x);
                menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
                menu_add_item_menu_tooltip(array_menu_window_settings,"Changes Window Size Width Zoom");
                menu_add_item_menu_ayuda(array_menu_window_settings,"Changes Window Size Width Zoom");

                menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_zoom_height,menu_interface_zoom_cond,
                    "Window Size Height Zoom","Zoom Tamaño Ventana Alto","Zoom Tamany Finestra Alt");
                menu_add_item_menu_sufijo_format(array_menu_window_settings," [%d]",zoom_y);
                menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
                menu_add_item_menu_tooltip(array_menu_window_settings,"Changes Window Size Height Zoom");
                menu_add_item_menu_ayuda(array_menu_window_settings,"Changes Window Size Height Zoom");
            }



            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_zoom_autochange_big_display,NULL,
                "Auto-adjust zoom for large displays","Autoajustar Zoom en pantalla grande","Autoajustar Zoom en pantalla gran");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(autochange_zoom_big_display.v ? 'X' : ' ' ));
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
            menu_add_item_menu_tooltip(array_menu_window_settings,"Autochange to zoom 1 when switching to machine with large display (Next, QL, CPC, ...)");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Autochange to zoom 1 when switching to machine with large display (Next, QL, CPC, ...)");
        }

        menu_add_item_menu_separator(array_menu_window_settings);






        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Frameskip ---","--- Saltar Frames ---","--- Saltar Frames ---");

        int fps;
        int divisor=frameskip+1;
        if (divisor==0) {
            fps=get_frequency_refresh_video(); //Esto no deberia suceder nunca. Pero lo hacemos por una posible division por 0 (si frameskip fuera -1)
        }
        else {
            fps=get_frequency_refresh_video()/divisor;
        }

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_frameskip,NULL,
            "F~~rameskip","Saltar F~~rames","Saltar F~~rames");
        menu_add_item_menu_sufijo_format(array_menu_window_settings," [%d] (%d FPS)",frameskip,fps);
        menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
        //menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_frameskip,NULL,"    F~~rameskip [%d] (%d FPS)",frameskip,fps);
        //menu_add_item_menu_spanish_format(array_menu_window_settings,"[%d] Saltar F~~rames (%d FPS)",frameskip,fps);
        menu_add_item_menu_shortcut(array_menu_window_settings,'r');
        menu_add_item_menu_tooltip(array_menu_window_settings,"Sets the number of frames to skip every time the screen needs to be refreshed");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Sets the number of frames to skip every time the screen needs to be refreshed");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_frameskip_draw_zxdesktop_background,NULL,
            "Frameskip on DAVID Desktop background","Frameskip en fondo DAVID Desktop","Frameskip al fons del DAVID Desktop");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c]  ",(frameskip_draw_zxdesktop_background.v ? 'X' : ' ')  );
        menu_add_item_menu_tooltip(array_menu_window_settings,"Apply frameskip when drawing DAVID Desktop background");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Apply frameskip when drawing DAVID Desktop background");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);


        menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_autoframeskip,NULL,"[%c] ~~%s",
                (autoframeskip.v ? 'X' : ' '),
                menu_get_string_language("Auto Frameskip")
        );

        menu_add_item_menu_shortcut(array_menu_window_settings,'a');
        menu_add_item_menu_tooltip(array_menu_window_settings,"Let ZEsarUX decide when to skip frames");
        menu_add_item_menu_ayuda(array_menu_window_settings,"ZEsarUX skips frames when the host cpu use is too high. Then skiping frames the cpu use decreases");



        if (autoframeskip.v) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_no_autoframeskip_move_windows,NULL,
                "Also when moving objects","También al mover objetos","També al moure objectes");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c]  ",(auto_frameskip_even_when_movin_windows.v ? 'X' : ' ')
            );
            menu_add_item_menu_tooltip(array_menu_window_settings,"Autoframeskip even when moving icons or windows or resizing windows");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Autoframeskip even when moving icons or windows or resizing windows. Enabling it uses less cpu when moving or resizing objects but "
                "can make objects disappear or not refresh quickly. Disabling it enhances refreshing objects when moving but uses more cpu and may slow down emulation");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
        }


#ifdef EMULATE_RASPBERRY
        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_rpi_performance_params,NULL,
            "RPi slow improve performance","RPi lenta mejorar rendimiento","RPi lenta millorar rendiment");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(cambio_parametros_maquinas_lentas.v ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_window_settings,"Change some performance parameters (frameskip, realvideo, etc) on slow machines like Rpi 1");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Change some performance parameters (frameskip, realvideo, etc) on slow machines like Rpi 1");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

#endif


        menu_add_item_menu_separator(array_menu_window_settings);

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Footer ---","--- Footer ---","--- Footer ---");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_footer,menu_interface_fullscreen_cond,"[%c] F~~ooter",(menu_footer ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_window_settings,'o');
        menu_add_item_menu_tooltip(array_menu_window_settings,"Show on footer some machine information");
        menu_add_item_menu_ayuda(array_menu_window_settings,"Show on footer some machine information, like tape loading");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);


        if (menu_footer) {
            menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_show_fps,NULL,"[%c]  F~~PS",(screen_show_fps.v ? 'X' : ' ') );
            menu_add_item_menu_spanish_format(array_menu_window_settings,"[%c]  F~~PS",(screen_show_fps.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_window_settings,'p');
            menu_add_item_menu_tooltip(array_menu_window_settings,"Show FPS on footer");
            menu_add_item_menu_ayuda(array_menu_window_settings,"It tells the current FPS");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);

        }


        //Uso cpu no se ve en windows
#ifndef MINGW
        if (menu_footer) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_show_cpu_usage,NULL,
                "~~CPU usage","Uso ~~CPU","Us ~~CPU");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c]  ",(screen_show_cpu_usage.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_window_settings,'c');
            menu_add_item_menu_tooltip(array_menu_window_settings,"Show CPU usage on footer");
            menu_add_item_menu_ayuda(array_menu_window_settings,"It tells you how much host cpu machine is using ZEsarUX. So it's better to have it low. "
                                                            "Higher values mean you need a faster host machine to use ZEsarUX");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
        }
#endif

        //temperatura cpu solo se ve en Linux
#ifdef __linux__
        if (menu_footer) {
            menu_add_item_menu_format(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_show_cpu_temp,NULL,"[%c]  CPU temperature",(screen_show_cpu_temp.v ? 'X' : ' ') );
            menu_add_item_menu_spanish_format(array_menu_window_settings,"[%c]  Temperatura CPU",(screen_show_cpu_temp.v ? 'X' : ' ') );
            //menu_add_item_menu_shortcut(array_menu_window_settings,'c');
            menu_add_item_menu_tooltip(array_menu_window_settings,"Show CPU temperature on footer");
            menu_add_item_menu_ayuda(array_menu_window_settings,"It tells the temperature of the main CPU");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);

        }
#endif





        //Con driver cocoa, no permitimos cambiar a otro driver
        if (strcmp(scr_new_driver_name,"cocoa")) {
            menu_add_item_menu_separator(array_menu_window_settings);

            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_change_video_driver,menu_change_video_driver_cond,
                "Video Driver","Driver Video","Driver Video");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);
            //no decir que se cierre porque si no al pulsar en el video driver, se cerraria
            //menu_add_item_menu_se_cerrara(array_menu_window_settings);
            menu_add_item_menu_genera_ventana(array_menu_window_settings);
        }

        menu_add_item_menu_separator(array_menu_window_settings);


        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Emulated Display ---","--- Pantalla Emulada ---","--- Pantalla Emulada ---");


        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_interface_border,menu_interface_border_cond,
            "~~Border","~~Border","~~Border");
        menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ", (border_enabled.v==1 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_window_settings,'b');



        //Buscamos la ventana asi en vez de usar ventana_video_output_esta_abierta() porque si se ha cerrado la ventana
        //desde process switch por ejemplo, la variable de cierre ventana_video_output_abierta no se ha actualizado
        int ventana_abierta=0;

        zxvision_window *ventana_buscada=zxvision_find_window_in_background("emulateddisplay");

        if (ventana_buscada!=NULL) ventana_abierta=1;

        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_main_window_setting_emulated_display,NULL,
            "Position","Posición","Posició");
        menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
        if (ventana_abierta) {
            menu_add_item_menu_sufijo_format(array_menu_window_settings," [Windowed]");
            menu_add_item_menu_genera_ventana(array_menu_window_settings);
            menu_add_item_menu_se_cerrara(array_menu_window_settings);
        }
        else {
            menu_add_item_menu_sufijo_format(array_menu_window_settings," [Docked]");
            menu_add_item_menu_genera_ventana(array_menu_window_settings);
            menu_add_item_menu_se_cerrara(array_menu_window_settings);
        }
        menu_add_item_menu_tooltip(array_menu_window_settings,"If the emulated display is docked to top-left corner or is rendered on a window");
        menu_add_item_menu_ayuda(array_menu_window_settings,"If the emulated display is docked to top-left corner or is rendered on a window");
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        if (ventana_abierta) {
            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,NULL,NULL,
                "Fit image to window","Ajustar imagen a la ventana","Ajustar la imatge a la finestra");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(setting_emulated_display_win_zoom_fit.v ? 'X' : ' '));
            menu_add_item_menu_opcion_conmuta(array_menu_window_settings,&setting_emulated_display_win_zoom_fit);
            menu_add_item_menu_tooltip(array_menu_window_settings,"Scale the emulated display to fill its window");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Scale the emulated display to fit the available area of its window. The image is resized when the window size changes.");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);

            if (setting_emulated_display_win_zoom_fit.v) {
                menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,NULL,NULL,
                    "Keep proportions","Mantener proporciones","Mantenir proporcions");
                menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(setting_emulated_display_win_zoom_fit_keep_proportion.v ? 'X' : ' '));
                menu_add_item_menu_opcion_conmuta(array_menu_window_settings,&setting_emulated_display_win_zoom_fit_keep_proportion);
                menu_add_item_menu_tooltip(array_menu_window_settings,"Keep proportions on the emulated display when fit image to window");
                menu_add_item_menu_ayuda(array_menu_window_settings,"Keep proportions on the emulated display when fit image to window");
                menu_add_item_menu_es_avanzado(array_menu_window_settings);
            }

            menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,NULL,NULL,
                "Autoresize","Autoredimensionar","Autoredimensionar");
            menu_add_item_menu_prefijo_format(array_menu_window_settings,"[%c] ",(setting_emulated_display_win_autoresize.v ? 'X' : ' '));
            menu_add_item_menu_opcion_conmuta(array_menu_window_settings,&setting_emulated_display_win_autoresize);
            menu_add_item_menu_tooltip(array_menu_window_settings,"Autoresize the emulated display when changing machine");
            menu_add_item_menu_ayuda(array_menu_window_settings,"Autoresize the emulated display when changing machine");
            menu_add_item_menu_es_avanzado(array_menu_window_settings);

        }



        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_main_window_special_effects,NULL,
            "FX","FX","FX");
        menu_add_item_menu_prefijo(array_menu_window_settings,"    ");
        menu_add_item_menu_shortcut(array_menu_window_settings,'x');
        //menu_add_item_menu_tiene_submenu(array_menu_window_settings);
        menu_add_item_menu_genera_ventana(array_menu_window_settings);
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_separator(array_menu_window_settings);


        menu_add_item_menu_en_es_ca(array_menu_window_settings,MENU_OPCION_NORMAL,menu_colour_settings,NULL,
            "Colour settings","Opciones de colores","Opcions de colors");
        menu_add_item_menu_tiene_submenu(array_menu_window_settings);
        menu_add_item_menu_es_avanzado(array_menu_window_settings);

        menu_add_item_menu_separator(array_menu_window_settings);
        menu_add_item_menu_es_avanzado(array_menu_window_settings);


        menu_add_ESC_item(array_menu_window_settings);

        //retorno_menu=menu_dibuja_menu_no_title_lang(&window_settings_opcion_seleccionada,&item_seleccionado,array_menu_window_settings,"ZEsarUX Window Settings" );
        menu_add_item_menu_index_full_path(array_menu_window_settings,
            "Main Menu-> Settings-> Main Window","Menú Principal-> Opciones-> Ventana Principal","Menú Principal-> Opcions-> Finestra Principal");

        retorno_menu=menu_dibuja_menu(&main_window_settings_opcion_seleccionada,&item_seleccionado,array_menu_window_settings,
            "Main Window Settings","Opciones Ventana Principal","Opcions Finestra Principal" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_interface_change_gui_style_apply(MENU_ITEM_PARAMETERS)
{

    //Si se pulsa Enter
    zxvision_change_gui_style(valor_opcion);

    menu_init_footer();

    zxvision_restart_all_background_windows();

    salir_todos_menus=1;
}


//Al seleccionar un estilo, sin tener que pulsar enter, se aplica sobre la marcha
void menu_interface_change_gui_style_select(struct s_menu_item *item_seleccionado)
{
    //un poco de magia para reubicar la ventana en mismo sitio pese a cambios en char width
    int pos_x_pixeles=-1;
    int pos_y_pixeles=-1;

    if (zxvision_current_window!=NULL) {
        pos_x_pixeles=zxvision_current_window->x*menu_char_width;
        pos_y_pixeles=zxvision_current_window->y*menu_char_height;
    }


    menu_char_width=definiciones_estilos_gui[item_seleccionado->valor_opcion].char_width;
    menu_char_height=definiciones_estilos_gui[item_seleccionado->valor_opcion].char_height;

    if (pos_x_pixeles>=0 && pos_y_pixeles>=0) {
        int nueva_x=pos_x_pixeles/menu_char_width;
        int nueva_y=pos_y_pixeles/menu_char_height;

        //printf("Cambio a %d,%d\n",nueva_x,nueva_y);

        if (zxvision_out_bonds(nueva_x,nueva_y,zxvision_current_window->visible_width,zxvision_current_window->visible_height)) {
            nueva_x=menu_center_x()-zxvision_current_window->visible_width/2;
            nueva_y=menu_center_y()-zxvision_current_window->visible_height/2;
            //printf("Reasigno a %d,%d\n",nueva_x,nueva_y);
        }
        zxvision_set_xy_position(zxvision_current_window,nueva_x,nueva_y);

    }


    zxvision_change_gui_style_select_id(item_seleccionado->valor_opcion);

}

void menu_interface_change_gui_style_test(MENU_ITEM_PARAMETERS)
{
    menu_espera_no_tecla();
    menu_reset_counters_tecla_repeticion();


    int ancho=41;
    int alto=25;
    int x=menu_center_x()-ancho/2;
    int y=menu_center_y()-alto/2;


    zxvision_window ventana;

    zxvision_new_window(&ventana,x,y,ancho,alto,ancho-1,alto-2,"Style info");

    zxvision_draw_window(&ventana);

    int linea=0;

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"Normal Text");

    zxvision_print_string(&ventana,1,linea,ESTILO_GUI_TINTA_SELECCIONADO,ESTILO_GUI_PAPEL_SELECCIONADO,0,"Selected Text");
    if (ESTILO_GUI_MUESTRA_CURSOR) zxvision_print_string(&ventana,0,linea,ESTILO_GUI_TINTA_SELECCIONADO,ESTILO_GUI_PAPEL_SELECCIONADO,0,">");
    linea++;

    zxvision_print_string(&ventana,1,linea,ESTILO_GUI_TINTA_NO_DISPONIBLE,ESTILO_GUI_PAPEL_NO_DISPONIBLE,0,"Unavailable Text");
    if (ESTILO_GUI_MUESTRA_CURSOR) zxvision_print_string(&ventana,0,linea,ESTILO_GUI_TINTA_NO_DISPONIBLE,ESTILO_GUI_PAPEL_NO_DISPONIBLE,0,"x");
    linea++;


    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_SEL_NO_DISPONIBLE,ESTILO_GUI_PAPEL_SEL_NO_DISPONIBLE,0,"Unavailable Selected Text");

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_OPCION_MARCADA,ESTILO_GUI_PAPEL_OPCION_MARCADA,0,"Marked Text");

    //Así es tal como lo muestra en texto de volumen
    char warn_colour='0'+ESTILO_GUI_COLOR_AVISO;
    char buffer_text[64];
    sprintf(buffer_text,"$$%cWarning text",warn_colour);
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,buffer_text);

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"~~Hotkey");


    //El parpadeo es igual en todos los temas (de momento) pero también lo mostramos
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,1,"Flashing Text");

    z80_byte caracter_titulo=menu_retorna_caracter_espacio_titulo();
    char buffer_title_text[32];
    sprintf(buffer_title_text,"Title text %c%c%c",caracter_titulo,caracter_titulo,caracter_titulo);
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_TITULO,ESTILO_GUI_PAPEL_TITULO,0,buffer_title_text);

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_TITULO_INACTIVA,ESTILO_GUI_PAPEL_TITULO_INACTIVA,0,"Inactive Title Text");

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_PAPEL_NORMAL,ESTILO_GUI_COLOR_RECUADRO,0,"Window Box colour (this paper)");

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_PAPEL_NORMAL,ESTILO_GUI_COLOR_RECUADRO_INACTIVO,0,"Inactive Window Box colour (this paper)");

    //tinta waveform y tinta normal se usan a la vez en widget tipo speaker. por tanto interesa que no sean iguales
    //asi este item lo mostramos combinando los dos colores
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_COLOR_WAVEFORM,0,"Waveform colour (this paper)");

    //tinta 0 - negro es la de intensidad mas baja. papel el del unused
    //Poner una tinta negra normalmente a no ser que el papel vaya a ser negro tambien
    //Aunque no debería indicar color de zona usada visualmem en negro, pues en la ventana es el color al que se llegara (dependiendo intensidad),
    //segun la cantidad de accesos a memoria
    int tinta_visualmem_text=0;
    if (ESTILO_GUI_COLOR_UNUSED_VISUALMEM==0) {
        tinta_visualmem_text=7;
    }

    zxvision_print_string(&ventana,1,linea++,tinta_visualmem_text,ESTILO_GUI_COLOR_UNUSED_VISUALMEM,0,"Unused visualmem (this paper)");

    //En visual tape se deben poder distinguir ESTILO_GUI_COLOR_WAVEFORM de ESTILO_GUI_COLOR_BLOCK_VISUALTAPE
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_COLOR_WAVEFORM,ESTILO_GUI_COLOR_BLOCK_VISUALTAPE,0,"Visual tape block (this paper)");
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_CAMPO_SELECCIONABLE,ESTILO_GUI_PAPEL_CAMPO_SELECCIONABLE,0,"Selectable field");

    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"Ascii table:");
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"!\"#$%&\'()*+,-./0123456789:;<=>?@");
    zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`");


    if (si_complete_video_driver()) {
        //el 127 en teoria no es ascii
        //aunque en mis tipos de letras si que esta y lo pongo
        zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"abcdefghijklmnopqrstuvwxyz{|}~\x7f");
    }

    else {
        //Sin el 127 porque no es ascii y en drivers de texto no se veria
        zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"abcdefghijklmnopqrstuvwxyz{|}~");
    }


    if (si_complete_video_driver()) {

        zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,"Extra characters:");
        int i;

        //Aunque este buffer esta pensado para maximo 32 caracteres de la linea
        char buffer_extra[64];
        int posicion=0;
        for (i=128;i<128+ancho-2;i++,posicion++) {
            buffer_extra[posicion]=i;
        }

        buffer_extra[posicion]=0;
        zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,buffer_extra);

        posicion=0;
        for (;i<=MAX_CHARSET_GRAPHIC;i++,posicion++) {
            buffer_extra[posicion]=i;
        }

        buffer_extra[posicion]=0;
        zxvision_print_string(&ventana,1,linea++,ESTILO_GUI_TINTA_NORMAL,ESTILO_GUI_PAPEL_NORMAL,0,buffer_extra);
    }



    zxvision_draw_window_contents(&ventana);

    zxvision_wait_until_esc(&ventana);

    cls_menu_overlay();

    zxvision_destroy_window(&ventana);
}

void menu_interface_change_gui_day_night(MENU_ITEM_PARAMETERS)
{
    zxvision_change_gui_style_day_night.v ^=1;

    if (zxvision_change_gui_style_day_night.v) {
        //cambiar al estilo que toque ahora dia/noche
        zxvision_calculate_style_nightday();
        zxvision_change_gui_style_select_by_day_night();
    }

}

void menu_interface_change_gui_style(MENU_ITEM_PARAMETERS)
{
    int common_opcion_seleccionada=0; //estilo_gui_activo;


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    //Para poder asignar la linea al tema actual
    int conteo_items_menus=0;

    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        if (zxvision_change_gui_style_day_night.v==0) {
            int i;
            for (i=0;i<ESTILOS_GUI;i++) {

                if (!si_complete_video_driver() && definiciones_estilos_gui[i].require_complete_video_driver) {
                    //El estilo requiere video driver completo. Siguiente
                    //printf ("no puedo seleccionar: %s\n",definiciones_estilos_gui[i].nombre_estilo);


                    //Y ademas movemos el cursor al principio, pues hemos quitado uno al menos de la lista y el cursor no correspondera
                    //common_opcion_seleccionada=0;
                }

                else {
                    if (!strcasecmp(definiciones_estilos_gui[i].nombre_estilo,"ZEsarUX Plus")) {
                        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"--My favorites--");
                        conteo_items_menus++;
                    }

                    if (!strcasecmp(definiciones_estilos_gui[i].nombre_estilo,"CPC")) {
                        menu_add_item_menu_separator(array_menu_common);
                        conteo_items_menus++;
                        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"--OS/Computers/Apps--");
                        conteo_items_menus++;
                    }

                    if (!strcasecmp(definiciones_estilos_gui[i].nombre_estilo,"Bloody")) {
                        menu_add_item_menu_separator(array_menu_common);
                        conteo_items_menus++;
                        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"--15 colour based--");
                        conteo_items_menus++;
                    }

                    if (!strcasecmp(definiciones_estilos_gui[i].nombre_estilo,"ZEsarUX Tiny")) {
                        menu_add_item_menu_separator(array_menu_common);
                        conteo_items_menus++;
                        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"--Tiny styles--");
                        conteo_items_menus++;
                    }

                    if (!strcasecmp(definiciones_estilos_gui[i].nombre_estilo,"Clean")) {
                        menu_add_item_menu_separator(array_menu_common);
                        conteo_items_menus++;
                        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"--Misc--");
                        conteo_items_menus++;
                    }

                    if (i==estilo_gui_activo) common_opcion_seleccionada=conteo_items_menus;


                    menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_change_gui_style_apply,NULL,definiciones_estilos_gui[i].nombre_estilo);
                    menu_add_item_menu_valor_opcion(array_menu_common,i);
                    //Llamar a la funcion de cambio de estilo simplemente al mover el cursor y sin tener que pulsar enter
                    menu_add_item_menu_seleccionado(array_menu_common,menu_interface_change_gui_style_select);
                    conteo_items_menus++;
                }

            }

            menu_add_item_menu_separator(array_menu_common);
        }

        //Y opcion para probar estilo
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_change_gui_style_test,NULL,"Style ~~info");
        menu_add_item_menu_shortcut(array_menu_common,'i');

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_change_gui_day_night,NULL,
            "Change day/night","Cambio dia/noche","Canvi dia/nit");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zxvision_change_gui_style_day_night.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Change automatically to Solarized Light/Dark GUI style depending on current hour");
        menu_add_item_menu_ayuda(array_menu_common,"Change automatically to Solarized Light/Dark GUI style depending on current hour.\n"
            "From 08:00 to 19:59 will apply Solarized Light.\n"
            "From 20:00 to 07:59 will apply Solarized Dark"
        );


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&common_opcion_seleccionada,&item_seleccionado,array_menu_common,"Style");

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }



    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

    //Aplicamos el estilo, aun sin haber tenido que pulsar enter
    //Dado que al mover el cursor ya se esta medio aplicando (sin recrear las ventanas),
    //ahora se recrean y el color ya se vera bien
    menu_interface_change_gui_style_apply(estilo_gui_activo);

}

void menu_interface_hidemouse(MENU_ITEM_PARAMETERS)
{
    debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;
    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);



    mouse_pointer_shown.v ^=1;

    screen_init_pantalla_and_others_and_realjoystick();

    debug_printf(VERBOSE_INFO,"Creating Screen");

    menu_init_footer();


    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);

}

void menu_interface_restore_windows_geometry(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Restore windows geometry")) {
        util_clear_all_windows_geometry();
        zxvision_generic_message("Restore windows geometry","OK. All windows restored to their default positions and sizes");
    }
}

void menu_interface_reopen_background_windows_on_start(MENU_ITEM_PARAMETERS)
{
    menu_reopen_background_windows_on_start.v ^=1;
}


void menu_interface_allow_background_windows_always_force(MENU_ITEM_PARAMETERS)
{
    always_force_overlay_visible_when_menu_closed ^=1;
}

void menu_interface_allow_background_windows_delete_windows(void)
{
    zxvision_window_delete_all_windows();
    cls_menu_overlay();
}

void menu_interface_allow_background_windows(MENU_ITEM_PARAMETERS)
{

    //Borrar todas si vamos a desactivarlo
    if (menu_allow_background_windows) {
        menu_interface_allow_background_windows_delete_windows();
    }

    menu_allow_background_windows ^=1;

    /*if (menu_allow_background_windows) {
        menu_warn_message("DANGER! This is very EXPERIMENTAL! Put a windows in background (not menu window) by pressing F6");
    }*/

}

void menu_interface_multitask(MENU_ITEM_PARAMETERS)
{

    menu_multitarea=menu_multitarea^1;
    if (menu_multitarea==0) {
        audio_playing.v=0;
    }
    timer_reset();

}

void menu_interface_menu_emulation_paused(MENU_ITEM_PARAMETERS)
{
    menu_emulation_paused_on_menu ^=1;

    if (menu_emulation_paused_on_menu) {
        audio_playing.v=0;
    }

    timer_reset();
}

void menu_interface_hide_vertical_perc_bar(MENU_ITEM_PARAMETERS)
{
        menu_hide_vertical_percentaje_bar.v ^=1;
}



void menu_interface_hide_minimize_button(MENU_ITEM_PARAMETERS)
{
    menu_hide_minimize_button.v ^=1;
}

void menu_interface_hide_maximize_button(MENU_ITEM_PARAMETERS)
{
    menu_hide_maximize_button.v ^=1;
}

void menu_interface_hide_close_button(MENU_ITEM_PARAMETERS)
{
    menu_hide_close_button.v ^=1;
}

void menu_interface_invert_mouse_scroll(MENU_ITEM_PARAMETERS)
{
    menu_invert_mouse_scroll.v ^=1;
}

/*void menu_bw_no_multitask(MENU_ITEM_PARAMETERS)
{
    screen_bw_no_multitask_menu.v ^=1;
}*/

void menu_interface_force_confirm_yes(MENU_ITEM_PARAMETERS)
{
    force_confirm_yes.v ^=1;
}

/*
void menu_interface_force_atajo(MENU_ITEM_PARAMETERS)
{
        menu_force_writing_inverse_color.v ^=1;
}
*/

void menu_interface_tooltip(MENU_ITEM_PARAMETERS)
{
    tooltip_enabled.v ^=1;
    menu_tooltip_counter=0;
}


void menu_interface_disable_menu_mouse(MENU_ITEM_PARAMETERS)
{
    mouse_menu_disabled.v ^=1;
}




/*
void menu_interface_first_aid(MENU_ITEM_PARAMETERS)
{
    menu_disable_first_aid.v ^=1;
}
*/

void menu_interface_restore_first_aid(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno("Restore all first-use") ) {
        menu_first_aid_restore_all();
        zxvision_generic_message("Restore messages","OK. Restored all first-use messages");
    }
}

void menu_interface_charwidth_after_width_change(void)
{
    //Reorganizar ventanas en background segun nuevo tamaño caracter
    if (menu_allow_background_windows) zxvision_rearrange_background_windows(0,1);
}

//Esto solo aplica en el menu
z80_bit menu_allow_select_char_width_height_larger={0};

void menu_interface_charwidth(MENU_ITEM_PARAMETERS)
{
    menu_char_width--;
    if (menu_allow_select_char_width_height_larger.v==0 && menu_char_width>8) menu_char_width=8;

    if (menu_char_width<MIN_MENU_CHAR_WIDTH) {
        if (menu_allow_select_char_width_height_larger.v) menu_char_width=MAX_MENU_CHAR_WIDTH;
        else menu_char_width=8;
    }

    menu_interface_charwidth_after_width_change();


}

void menu_interface_charheight(MENU_ITEM_PARAMETERS)
{
    menu_char_height--;
    if (menu_allow_select_char_width_height_larger.v==0 && menu_char_height>8) menu_char_height=8;

    if (menu_char_height<MIN_MENU_CHAR_HEIGHT) {
        if (menu_allow_select_char_width_height_larger.v) menu_char_height=MAX_MENU_CHAR_HEIGHT;
        else menu_char_height=8;
    }

    menu_interface_charwidth_after_width_change();


}


void menu_interface_hide_submenu_indicator(MENU_ITEM_PARAMETERS)
{
    menu_hide_submenu_indicator.v ^=1;
}

void menu_interface_charset(MENU_ITEM_PARAMETERS)
{

    user_charset++;
    if (charset_list[user_charset].puntero==NULL) user_charset=-1;

    set_user_charset();

}

void menu_interface_hide_background_button_on_inactive(MENU_ITEM_PARAMETERS)
{
    menu_hide_background_button_on_inactive.v ^=1;
}

void menu_interface_bw_no_multitask(MENU_ITEM_PARAMETERS)
{
    screen_machine_bw_no_multitask.v ^=1;
}

void menu_interface_mix_menu(MENU_ITEM_PARAMETERS)
{
    screen_menu_mix_method++;
    if (screen_menu_mix_method==MAX_MENU_MIX_METHODS) screen_menu_mix_method=0;
}

void menu_interface_mix_tranparency(MENU_ITEM_PARAMETERS)
{


    char string_trans[3];

        sprintf (string_trans,"%d",screen_menu_mix_transparency);

        menu_ventana_scanf("Transparency? (0-95)",string_trans,3);

        int valor=parse_string_to_number(string_trans);
    if (valor<0 || valor>95) {
        debug_printf (VERBOSE_ERR,"Invalid value");
    }

    else {
        screen_menu_mix_transparency=valor;
    }


}


void menu_interface_reduce_bright_menu(MENU_ITEM_PARAMETERS)
{
    screen_menu_reduce_bright_machine.v ^=1;
}

void menu_special_fx_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_special_fx_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


/*
0=Menu por encima de maquina, si no es transparente
1=Menu por encima de maquina, si no es transparente. Y Color Blanco con brillo es transparente
2=Mix de los dos colores, con control de transparecnai
*/


        menu_add_item_menu_inicial_format(&array_menu_special_fx_settings,MENU_OPCION_NORMAL,menu_interface_mix_menu,NULL,"Menu Mix Method");
        menu_add_item_menu_spanish_catalan(array_menu_special_fx_settings,"Metodo mezclado menu","Metode barreja menu");
        menu_add_item_menu_sufijo_format(array_menu_special_fx_settings," [%s]",screen_menu_mix_methods_strings[screen_menu_mix_method] );
        menu_add_item_menu_prefijo(array_menu_special_fx_settings,"    ");
        menu_add_item_menu_tooltip(array_menu_special_fx_settings,"How to mix menu and the layer below");
        menu_add_item_menu_ayuda(array_menu_special_fx_settings,"How to mix menu and the layer below");

        if (screen_menu_mix_method==2) {
            menu_add_item_menu_en_es_ca(array_menu_special_fx_settings,MENU_OPCION_NORMAL,menu_interface_mix_tranparency,NULL,
                "Transparency","Transparencia","Transparencia");
            menu_add_item_menu_sufijo_format(array_menu_special_fx_settings," [%d%%]",screen_menu_mix_transparency );
            menu_add_item_menu_prefijo(array_menu_special_fx_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_special_fx_settings,"Transparency percentage to apply to menu");
            menu_add_item_menu_ayuda(array_menu_special_fx_settings,"Transparency percentage to apply to menu");
        }

        if (screen_menu_mix_method==0 || screen_menu_mix_method==1) {
            //Lo desactivo. Esto da problemas con footer
            /*
            menu_add_item_menu_format(array_menu_special_fx_settings,MENU_OPCION_NORMAL,menu_interface_reduce_bright_menu,NULL,"[%c] Darken when menu",(screen_menu_reduce_bright_machine.v ? 'X' : ' ' ) );
            menu_add_item_menu_tooltip(array_menu_special_fx_settings,"Darken layer below menu when menu open");
            menu_add_item_menu_ayuda(array_menu_special_fx_settings,"Darken layer below menu when menu open");
            */
        }



        menu_add_item_menu_en_es_ca(array_menu_special_fx_settings,MENU_OPCION_NORMAL,menu_interface_bw_no_multitask,NULL,
            "B&W on menu+no multitask","B&N en menu+no multitarea","B&N al menu+no multitasca");
        menu_add_item_menu_prefijo_format(array_menu_special_fx_settings,"[%c] ",(screen_machine_bw_no_multitask.v ? 'X' : ' ' ) );
        menu_add_item_menu_tooltip(array_menu_special_fx_settings,"Grayscale layer below menu when menu opened and multitask is disabled");
        menu_add_item_menu_ayuda(array_menu_special_fx_settings,"Grayscale layer below menu when menu opened and multitask is disabled");




        menu_add_item_menu_separator(array_menu_special_fx_settings);

        menu_add_ESC_item(array_menu_special_fx_settings);

        retorno_menu=menu_dibuja_menu(&special_fx_settings_opcion_seleccionada,&item_seleccionado,array_menu_special_fx_settings,
            "Special FX Settings","Opciones Efectos Especiales","Opcions Efectes Especials" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_interface_mouse_right_esc(MENU_ITEM_PARAMETERS)
{
    menu_mouse_right_send_esc.v ^=1;
}



void menu_interface_process_switcher_immutable(MENU_ITEM_PARAMETERS)
{
    setting_process_switcher_immutable.v ^=1;

    process_switcher_sync_immutable_setting();
}



void menu_interface_process_switcher_always_visible(MENU_ITEM_PARAMETERS)
{
    setting_process_switcher_always_visible.v ^=1;

    process_switcher_sync_always_visible_setting();
}

void menu_interface_process_switcher_always_left_bottom(MENU_ITEM_PARAMETERS)
{
    setting_process_switcher_force_left_bottom.v ^=1;

    process_switcher_sync_always_left_bottom_setting();

}

void menu_interface_charset_customfile(MENU_ITEM_PARAMETERS)
{
    char *filtros[3];

    filtros[0]="bin";
    filtros[1]="chr";
    filtros[2]=0;


    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de cinta
    //si no hay directorio, vamos a rutas predefinidas
    if (char_set_customfile_path[0]==0) menu_chdir_sharedfiles();

    else {
        char directorio[PATH_MAX];
        util_get_dir(char_set_customfile_path,directorio);
        //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

        //cambiamos a ese directorio, siempre que no sea nulo
        if (directorio[0]!=0) {
            debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
            zvfs_chdir(directorio);
        }
    }


    menu_filesel("Select file",filtros,char_set_customfile_path);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);

    set_user_charset();


}

void menu_interface_charset_get_from_game(MENU_ITEM_PARAMETERS)
{
    //Obtenerlo de la variable del sistema chars

    z80_int puntero=peek_word_no_time(23606);

    puntero +=256;

    int i;

    for (i=0;i<768;i++) {
        char_set_customfile[i]=peek_byte_no_time(puntero++);
    }

    menu_interface_change_gui_style_test(0);

    if (menu_confirm_yesno("Ok charset to save to disk?")) {
        strcpy(char_set_customfile_path,"customcharset.bin");

        FILE *ptr_binaryfile_save;
        ptr_binaryfile_save=fopen(char_set_customfile_path,"wb");
        if (!ptr_binaryfile_save) {

            debug_printf (VERBOSE_ERR,"Unable to open Binary file %s",char_set_customfile_path);
            return;
        }

        else {
            fwrite(char_set_customfile,1,768,ptr_binaryfile_save);

            fclose(ptr_binaryfile_save);

            menu_generic_message_format("Ok file saved","File name is: %s",char_set_customfile_path);
        }

    }

    else {
        //Dejarlo como estaba
        set_user_charset();
    }
}

void menu_interface_not_change_frame_when_resize_zone(MENU_ITEM_PARAMETERS)
{
    menu_change_frame_when_resize_zone.v ^=1;
}

void menu_item_old_behaviour_close_menus(MENU_ITEM_PARAMETERS)
{
    menu_old_behaviour_close_menus.v ^=1;
}

void menu_interface_enable_topbar_menu(MENU_ITEM_PARAMETERS)
{
    zxvision_topbar_menu_enabled.v ^=1;

    if (zxvision_topbar_menu_enabled.v) {
        //Cambiar nombres cortos/largos de menus en topbar segun si DAVID desktop activado o no
        topbar_guess_show_short_menu_names_variable();

        //hacerla visible momentaneamente para que el usuario la vea
        topbar_make_topbar_visible();
    }

    //Comprobar posiciones iconos y reajustar
    //Debido a que con topbar dejamos que los iconos empiecen mas arriba que cuando hay botones superiores
    zxvision_check_all_configurable_icons_positions(0);

    zxvision_reorder_configurable_icons_if_auto();
}

void menu_interface_previous_submenus(MENU_ITEM_PARAMETERS)
{
    if (menu_show_submenus_tree.v) {
        menu_dibuja_submenu_cierra_todos_submenus();
        menu_show_submenus_tree.v=0;
    }

    else menu_show_submenus_tree.v=1;
}

void menu_use_speccy_keys(MENU_ITEM_PARAMETERS)
{
    zxvision_setting_use_speccy_keys.v ^=1;
}

void menu_interface_hide_minimized_windows(MENU_ITEM_PARAMETERS)
{
    zxvision_hide_minimized_windows.v ^=1;
}

void menu_interface_allow_windows_beyond_limit(MENU_ITEM_PARAMETERS)
{
    zxvision_allow_windows_beyond_limit.v ^=1;
}

void menu_settings_apps_ay_piano_grafico(MENU_ITEM_PARAMETERS)
{
    setting_mostrar_ay_piano_grafico.v ^=1;
}



void menu_settings_apps(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_process_switcher_immutable,NULL,
            "Process Dock immutable","Dock de Procesos inmutable","Dock de Processos inmutable");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(setting_process_switcher_immutable.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Massive actions on menu Windows, like minimize all, cascade, etc, don't affect the Process Dock window");
        menu_add_item_menu_ayuda(array_menu_common,"Massive actions on menu Windows, like minimize all, cascade, etc, don't affect the Process Dock window");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_process_switcher_always_visible,NULL,
            "Process Dock always visible","Dock de Procesos siempre visible","Dock de Processos sempre visible");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(setting_process_switcher_always_visible.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Process Dock is always visible (on top of all windows)");
        menu_add_item_menu_ayuda(array_menu_common,"Process Dock is always visible (on top of all windows)");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_process_switcher_always_left_bottom,NULL,
            "Process Dock force left-bottom","Dock de Procesos forzar izquierda-abajo","Dock de Processos forçar esquerra-avall");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(setting_process_switcher_force_left_bottom.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Process Dock is always located on left-bottom");
        menu_add_item_menu_ayuda(array_menu_common,"Process Dock is always located on left-bottom");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
            "Process Dock one row","Dock de Procesos una fila","Dock de Processos una fila");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(setting_process_switcher_only_one_row.v ? 'X' : ' ') );
        menu_add_item_menu_opcion_conmuta(array_menu_common,&setting_process_switcher_only_one_row);
        menu_add_item_menu_tooltip(array_menu_common,"Process Dock shows only one row of icons");
        menu_add_item_menu_ayuda(array_menu_common,"Process Dock shows only one row of icons");

        if (si_complete_video_driver() ) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_apps_ay_piano_grafico,NULL,"    Piano Type");
            menu_add_item_menu_spanish_catalan(array_menu_common,"    Tipo Piano","    Tipus Piano");
            menu_add_item_menu_sufijo_format(array_menu_common," [%s]",(setting_mostrar_ay_piano_grafico.v ? "Graphic" : "Text") );
            menu_add_item_menu_tooltip(array_menu_common,"Shows AY/Beeper Piano window with graphic or with text");
            menu_add_item_menu_ayuda(array_menu_common,"Shows AY/Beeper Piano window with graphic or with text");
            menu_add_item_menu_es_avanzado(array_menu_common);

        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> ZX Vision-> Apps",
            "Menú Principal-> Opciones-> ZX Vision-> Apps",
            "Menú Principal-> Opcions-> ZX Vision-> Apps");

        retorno_menu=menu_dibuja_menu(&settings_apps_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Apps Settings","Opciones Apps","Opcions Apps" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}



void menu_settings_windows_features(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_vertical_perc_bar,NULL,
            "Percentage bar","Barra de porcentaje","Barra de percentatge");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_vertical_percentaje_bar.v==0 ? 'X' : ' ') );
        //menu_add_item_menu_shortcut(array_menu_common,'p');
        menu_add_item_menu_tooltip(array_menu_common,"Shows vertical percentage bar on the right of text windows and file browser");
        menu_add_item_menu_ayuda(array_menu_common,"Shows vertical percentage bar on the right of text windows and file browser");
        menu_add_item_menu_es_avanzado(array_menu_common);


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_minimize_button,NULL,
            "Minimize button","Botón de minimizar","Botó de minimitzar");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_minimize_button.v ? ' ' : 'X') );
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_maximize_button,NULL,
            "Maximize button","Botón de maximizar","Botó de maximitzar");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_maximize_button.v ? ' ' : 'X') );
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_close_button,NULL,
            "Close button","Botón de cerrar","Botó de tancar");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_close_button.v ? ' ' : 'X') );
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_minimized_windows,NULL,
            "Hide minimized windows","Ocultar ventanas minimizadas","Ocultar finestres minimitzades");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zxvision_hide_minimized_windows.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Hide minimized windows");
        menu_add_item_menu_ayuda(array_menu_common,"Hide minimized windows. "
            "Only minimized windows that are applications that can be backgrounded are hidden. "
            "Hidden minimized windows can be seen on the Process Dock"
            );
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_allow_windows_beyond_limit,NULL,
            "Allow windows beyond limits","Permitir ventanas fuera límites","Permetre finestres fora límits");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zxvision_allow_windows_beyond_limit.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Allow windows beyond limits");
        menu_add_item_menu_ayuda(array_menu_common,"Allow windows beyond limits");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_background_button_on_inactive,NULL,
            "Background button on inactive","Botón de background en inactivo","Botó de background a inactiu");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_background_button_on_inactive.v ? ' ' : 'X') );
        menu_add_item_menu_tooltip(array_menu_common,"Shows background button flashing on inactive windows");
        menu_add_item_menu_ayuda(array_menu_common,"Shows background button flashing on inactive windows");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_not_change_frame_when_resize_zone,NULL,
            "Change frame over resize","Cambiar marco encima redimensionado","Canviar marc sobre redimensionat");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_change_frame_when_resize_zone.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Change frame window when mouse is over resize zone");
        menu_add_item_menu_ayuda(array_menu_common,"Change frame window when mouse is over resize zone");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_invert_mouse_scroll,NULL,
            "Invert mouse scroll","Invertir scroll raton","Invertir scroll ratoli");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_invert_mouse_scroll.v ? 'X' : ' ') );
        menu_add_item_menu_es_avanzado(array_menu_common);


        if (menu_allow_background_windows && menu_multitarea && save_configuration_file_on_exit.v) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_reopen_background_windows_on_start,NULL,
                "Reopen windows on start","Reabrir ventanas al inicio","Reobrir finestres al inici");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_reopen_background_windows_on_start.v ? 'X' : ' ') );
        }


        menu_add_item_menu_separator(array_menu_common);


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_restore_windows_geometry,NULL,
            "    Restore windows geometry","    Restaurar geometria ventanas","    Restaurar geometria finestres");
        menu_add_item_menu_tooltip(array_menu_common,"Restore all windows positions and sizes to their default values");
        menu_add_item_menu_ayuda(array_menu_common,"Restore all windows positions and sizes to their default values");
        menu_add_item_menu_add_flags(array_menu_common,MENU_ITEM_FLAG_SE_CERRARA | MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO);
        //menu_add_item_menu_se_cerrara(array_menu_common);
        //menu_add_item_menu_es_avanzado(array_menu_common);





        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> ZX Vision-> Window features",
            "Menú Principal-> Opciones-> ZX Vision-> Características Ventanas",
            "Menú Principal-> Opcions-> ZX Vision-> Característiques Finestres");

        retorno_menu=menu_dibuja_menu(&settings_windows_features_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Window features Settings","Opciones Características Ventanas","Opcions Característiques Finestres" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_interface_reduce_menu_width_half(MENU_ITEM_PARAMETERS)
{
    if (screen_reduce_menu_ancho==1) {
        screen_reduce_menu_ancho=2;

        zxvision_rearrange_background_windows(0,1);
    }
    else screen_reduce_menu_ancho=1;
}

void menu_interface_reduce_menu_height_half(MENU_ITEM_PARAMETERS)
{
    if (screen_reduce_menu_alto==1) {
        screen_reduce_menu_alto=2;

        zxvision_rearrange_background_windows(0,1);
    }
    else screen_reduce_menu_alto=1;
}

void menu_topmenu_items_visibility_switch(MENU_ITEM_PARAMETERS)
{
    int indice=valor_opcion+1;

    topbar_switch_topmenus_visibles(indice);

    menu_topbarmenu_crear_indice_posiciones();
}


void menu_topmenu_short_names(MENU_ITEM_PARAMETERS)
{
    topbar_show_short_menu_names ^=1;

    menu_topbarmenu_crear_indice_posiciones();
}

void menu_topmenu_items_visibility(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    char *menu_items_strings[]={"Smartload","Snapshot","Machine","Audio","Display","Storage","Debug","Network","Windows","Settings","Help",NULL};


    do {

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_UNASSIGNED,NULL,NULL,"");

        int i;

        for (i=0;menu_items_strings[i]!=NULL;i++) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_topmenu_items_visibility_switch,NULL,"%s",menu_items_strings[i]);
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(topbar_get_topmenus_visibles(i+1) ? 'X' : ' ' ));
            menu_add_item_menu_valor_opcion(array_menu_common,i);
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> ZX Vision-> Top menu items visibility",
            "Menú Principal-> Opciones-> ZX Vision-> Visibilidad items menú superior",
            "Menú Principal-> Opcions-> ZX Vision-> Visibilitat items menú superior");

        retorno_menu=menu_dibuja_menu(&topmenu_items_visibility_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Top menu items visibility","Visibilidad items menú superior","Visibilitat items menú superior" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_zxvision_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Appearance ---","--- Apariencia ---","--- Aparença ---");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_change_gui_style,NULL,
            "    ~~Style","    E~~stilo","    E~~stil");

        menu_add_item_menu_sufijo_format(array_menu_common," [%s]",definiciones_estilos_gui[estilo_gui_activo].nombre_estilo);


        menu_add_item_menu_shortcut(array_menu_common,'s');
        menu_add_item_menu_tooltip(array_menu_common,"Change GUI Style");
                menu_add_item_menu_ayuda(array_menu_common,"You can switch between:\n"
                    "- ZEsarUX Plus: default style\n"
                    "- ZEsarUX: old default style\n"
                    "- ZEsarUX Matte: same as ZEsarUX style but less shiny\n"
                    "- ZXSpectr: my first emulator created on 1996, that worked on MS-DOS and Windows\n"
                    "- ManSoftware: style using my own font I created when I was a child ;)\n"
                    "- CPC: Amstrad CPC style\n"
                    "- MSX: MSX style\n"
                    "- QL: Sinclair QL style\n"
                    "- Sam: Sam Coupe style\n"
                    "- Z88: Z88 style\n"
                    "- ZX80/81: ZX80&81 style\n"
                    "- AmigaOS: AmigaOS 1.3 style\n"
                    "- AtariTOS: Atari TOS style\n"
                    "- BeOS: BeOS operating system style\n"
                    "- OS/2: OS/2 operating system style\n"
                    "- QNX: QNX operating system style\n"
                    "- RetroMac: MacOS classic style\n"
                    "- RiscOS: RiscOS operating system style\n"
                    "- TempleOS: TempleOS operating system style\n"
                    "- Borland: Borland MS-DOS programs style\n"
                    "- Turbovision: Borland Turbovision GUI style\n"
                    "- Bloody: Red style\n"
                    "- Grass: Green style\n"
                    "- Ocean: Blue style\n"
                    "- Panther: Pink style\n"
                    "- Sky: Cyan style\n"
                    "- Sunny: Yellow style\n"
                    "- Clean: Simple style with black & white menus\n"
                    "- CleanInverse: Same style as previous but using inverted colours\n"
                    "- Solarized Dark/Light: Solarized styles\n"
                    "\nNote: Some styles (like Solarized) need a full video driver, can't be set on curses or aalib for example"

                    );

        //Decimos que saldra una lista con estilos (es como si fuera una ventana aunque llama a funcion de menu)
        //ademas si mantuviera los submenus abiertos, el estilo no aplica bien los colores al momento a los submenus y se ve feo
        menu_add_item_menu_genera_ventana(array_menu_common);



        if (si_complete_video_driver() ) {

            char temp_charset[MAX_CHARSET_NAME];

            if (user_charset>=0) {
                sprintf(temp_charset," [%s]",charset_list[user_charset].nombre);
            }
            else {
                strcpy(temp_charset," [ ]");
            }


            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_charset,NULL,
                "    Custom charset","    Charset personalizado","    Charset personalitzat");
            menu_add_item_menu_sufijo(array_menu_common,temp_charset);
            menu_add_item_menu_es_avanzado(array_menu_common);

            unsigned char *puntero=charset_list[user_charset].puntero;
            if (puntero==char_set_customfile) {
                char string_customcharset_file[20];
                menu_tape_settings_trunc_name(char_set_customfile_path,string_customcharset_file,20);

                menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_charset_customfile,NULL,
                    "    Custom file","    Archivo personalizado","    Arxiu personalitzat");
                menu_add_item_menu_sufijo_format(array_menu_common," [%s]",string_customcharset_file);
                menu_add_item_menu_tooltip(array_menu_common,"Allow to use your own charset file");
                menu_add_item_menu_ayuda(array_menu_common,"Allow to use your own charset file. Must be raw, 8x8 b&w, charset 32-127 (768 bytes)");
                menu_add_item_menu_es_avanzado(array_menu_common);

                if (MACHINE_IS_SPECTRUM) {
                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_charset_get_from_game,NULL,
                        "    Get from game","    Obtener del juego","    Obtenir del joc");
                    menu_add_item_menu_es_avanzado(array_menu_common);
                }
            }


        }

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
            "Allow set char size > 8",
            "Permitir fijar tamaño caracter > 8",
            "Permetre fixar tamany caràcter > 8");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_allow_select_char_width_height_larger.v ? 'X' : ' ' ));
        menu_add_item_menu_opcion_conmuta(array_menu_common,&menu_allow_select_char_width_height_larger);
        menu_add_item_menu_es_avanzado(array_menu_common);


        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_charwidth,NULL,"Char width");
        menu_add_item_menu_spanish_catalan(array_menu_common,"Ancho de caracter","Ample de caracter");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",menu_char_width);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_es_avanzado(array_menu_common);
        //menu_add_item_menu_shortcut(array_menu_common,'i');
        menu_add_item_menu_tooltip(array_menu_common,"Character width");
        menu_add_item_menu_ayuda(array_menu_common,"Character width. You can reduce it so allowing more text columns in a window");


        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_charheight,NULL,"Char height");
        menu_add_item_menu_spanish_catalan(array_menu_common,"Altura de caracter","Alçada de caracter");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",menu_char_height);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_es_avanzado(array_menu_common);
        menu_add_item_menu_tooltip(array_menu_common,"Character height");
        menu_add_item_menu_ayuda(array_menu_common,"Character height. You can reduce it so allowing more text rows in a window");


        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_reduce_menu_width_half,NULL,"Half menu available width");
        menu_add_item_menu_spanish_catalan(array_menu_common,"Mitad ancho disponible menús","Meitat ample disponible menús");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(screen_reduce_menu_ancho==2 ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Reduce menu width to half");
        menu_add_item_menu_ayuda(array_menu_common,"Reduce available width for menus to half");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_reduce_menu_height_half,NULL,"Half menu available height");
        menu_add_item_menu_spanish_catalan(array_menu_common,"Mitad alto disponible menús","Meitat alt disponible menús");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(screen_reduce_menu_alto==2 ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Reduce menu height to half");
        menu_add_item_menu_ayuda(array_menu_common,"Reduce available height for menus to half");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Menu Behaviour ---","--- Comportamiento menús ---","--- Comportament menús ---");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_enable_topbar_menu,NULL,
            "Show Top Menu","Mostrar Menú Superior","Mostrar Menú Superior");
        menu_add_item_menu_tooltip(array_menu_common,"Enable a Top Menu");
        menu_add_item_menu_ayuda(array_menu_common,"Enable a Top Menu. It disables the upper buttons. "
            "Pressing F5 one opens the Top Menu, pressing F5 twice opens the Main Menu"
            );
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (zxvision_topbar_menu_enabled.v ? 'X' : ' ') );
        //menu_add_item_menu_es_avanzado(array_menu_common);

        if (zxvision_topbar_menu_enabled.v) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_topmenu_items_visibility,NULL,
                "Top menu items visibility","Visibilidad items menú superior","Visibilitat items menú superior"
            );
            menu_add_item_menu_prefijo_format(array_menu_common,"    ");
            menu_add_item_menu_tooltip(array_menu_common,"Hide some menu items");
            menu_add_item_menu_ayuda(array_menu_common,"Hide some menu items");
            menu_add_item_menu_tiene_submenu(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                "Show Top Menu moving mouse to top","Mostrar Menú Superior al mover ratón arriba","Mostrar Menú Superior al moure ratolí a dalt");
            menu_add_item_menu_tooltip(array_menu_common,"Show Top Menu when moving mouse to top");
            menu_add_item_menu_ayuda(array_menu_common,"Show Top Menu when moving mouse to top. If disabled, Top Menu will only be opened when clicking mouse");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (zxvision_topbar_appears_move_mouse_top.v ? 'X' : ' ') );
            menu_add_item_menu_opcion_conmuta(array_menu_common,&zxvision_topbar_appears_move_mouse_top);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_topmenu_short_names,NULL,
                "Show Top Menu short menu names","Mostrar nombres de menús cortos en menú superior","Mostrar noms de menús curts en menú superior");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (topbar_show_short_menu_names ? 'X' : ' ') );
        }


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_disable_menu_mouse,NULL,
            "Use mouse in menus","Usar ratón en los menús","Usar ratolí als menús");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (mouse_menu_disabled.v==0 ? 'X' : ' ') );
        menu_add_item_menu_es_avanzado(array_menu_common);
        //menu_add_item_menu_shortcut(array_menu_common,'u');

        if (mouse_menu_disabled.v==0) {
            if (!strcmp(scr_new_driver_name,"xwindows")  || !strcmp(scr_new_driver_name,"sdl") || !strcmp(scr_new_driver_name,"cocoa") ) {
                menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hidemouse,NULL,
                    "Mouse pointer","Puntero del raton","Punter del ratolí");
                menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (mouse_pointer_shown.v==1 ? 'X' : ' ') );
                //menu_add_item_menu_shortcut(array_menu_common,'m');
                menu_add_item_menu_es_avanzado(array_menu_common);
            }

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_ignore_click_open_menu,NULL,
                "Mouse Cl~~ick opens menu","Cl~~ick raton abre menú","Cl~~ick ratolí obre menú");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (mouse_menu_ignore_click_open.v==0 ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_common,"Ignore mouse clicking to open menu or DAVID Desktop buttons");
            menu_add_item_menu_shortcut(array_menu_common,'i');
            menu_add_item_menu_ayuda(array_menu_common,"Disabling this will make mouse be ignored when clicking on "
                "the window to open menu or pressing DAVID Desktop buttons. The mouse can still be used when the menu is open");
            menu_add_item_menu_es_avanzado(array_menu_common);
        }

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_limit_menu_open,NULL,
            "Li~~mit menu opening","Li~~mitar apertura menú","Li~~mitar apertura menú");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_limit_menu_open.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'m');
        menu_add_item_menu_tooltip(array_menu_common,"Limit the action to open menu (F5 by default, joystick button)");
        menu_add_item_menu_ayuda(array_menu_common,"Limit the action to open menu (F5 by default, joystick button). To open it, you must press the key 3 times in one second");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_use_speccy_keys,NULL,
            "Use speccy keys","Usar teclas speccy","Usar tecles speccy");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zxvision_setting_use_speccy_keys.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"On menu interaction, use keys 5678 as cursors, caps shift+space for ESC, caps shift+ctrl for TAB, caps shift+ctrl+m for Open Menu (F5)");
        menu_add_item_menu_ayuda(array_menu_common,"On menu interaction, use keys 5678 as cursors, caps shift+space for ESC, caps shift+ctrl for TAB, caps shift+ctrl+m for Open Menu (F5)");
        menu_add_item_menu_es_avanzado(array_menu_common);



        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
            "Always show ~~hotkeys","Siempre mostrar ~~hotkeys","Sempre mostrar ~~hotkeys");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_force_writing_inverse_color.v ? 'X' : ' ') );
        menu_add_item_menu_opcion_conmuta(array_menu_common,&menu_force_writing_inverse_color);
        menu_add_item_menu_shortcut(array_menu_common,'h');
        menu_add_item_menu_tooltip(array_menu_common,"Force always show hotkeys");
        menu_add_item_menu_ayuda(array_menu_common,"Force always show hotkeys. By default it will only be shown after a timeout or wrong key pressed");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_force_confirm_yes,NULL,
            "Skip confirmation dialogs","Omitir diálogos de confirmación","Omet diàlegs de confirmació");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(force_confirm_yes.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Skip confirmation dialogs");
        menu_add_item_menu_ayuda(array_menu_common,"Skips confirmation dialogs and automatically answers \"Yes\".");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_hide_submenu_indicator,NULL,
            "Submenu indicator","Indicador de submenu","Indicador de submenu");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_hide_submenu_indicator.v==0 ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Shows submenu indicator character (>) on menu items with submenus");
        menu_add_item_menu_ayuda(array_menu_common,"Shows submenu indicator character (>) on menu items with submenus");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_previous_submenus,NULL,
            "Show previous submenus","Mostrar submenús previos","Mostrar submenús previs");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_show_submenus_tree.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Shows previous submenus");
        menu_add_item_menu_ayuda(array_menu_common,"Shows previous submenus");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_mouse_right_esc,NULL,
            "Right mouse button sends ESC","Botón derecho envia ESC","Botó dret envia ESC");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_mouse_right_send_esc.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Right button mouse simulate ESC key or secondary actions");
        menu_add_item_menu_ayuda(array_menu_common,"Right button mouse simulate ESC key or secondary actions");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_item_old_behaviour_close_menus,NULL,
            "Old menu behaviour (ESC, etc)","Antiguo comportamiento menú (ESC, etc)","Antic comportament menú (ESC, etc)");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_old_behaviour_close_menus.v ? 'X' : ' ' ));
        menu_add_item_menu_es_avanzado(array_menu_common);
        menu_add_item_menu_tooltip(array_menu_common,"Old menu behaviour reacts different to ESC key and closing app windows");
        menu_add_item_menu_ayuda(array_menu_common,"The Old menu behaviour:\n"
            "- ESC key always go back to the previous menu\n"
            "- When closing a window that's created from a menu, you will go back to the menu\n"
            "- Cursors left or right do nothing\n"
            "\n"
            "The New menu behaviour (starting from ZEsarUX X):\n"
            "- ESC key always closes all menus\n"
            "- When closing a window that's created from a menu, all menus will be closed\n"
            "- Cursor left go back to the previous menu, Cursor right activates the item (the same as Enter)\n"
        );


        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Task Management ---","--- Gestión de tareas ---","--- Gestió de tasques ---");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_multitask,NULL,
            "M~~ultitask","M~~ultitarea","M~~ultitasca");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (menu_multitarea==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_common,'u');
        menu_add_item_menu_tooltip(array_menu_common,"When multitask is disabled, both emulation, background windows and other menu features are stopped when opening the menu");
        menu_add_item_menu_ayuda(array_menu_common,"When multitask is disabled, both emulation, background windows and other menu features are stopped when opening the menu");


        if (menu_multitarea) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_menu_emulation_paused,NULL,
                "Sto~~p emulation in menus","Sto~~p emulación en los menús","Sto~~p emulació als menús");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_emulation_paused_on_menu ? 'X' : ' ' ));
            menu_add_item_menu_es_avanzado(array_menu_common);
            menu_add_item_menu_shortcut(array_menu_common,'p');
            menu_add_item_menu_tooltip(array_menu_common,"When multitask is enabled, you can disable emulation when opening the menus");
            menu_add_item_menu_ayuda(array_menu_common,"When multitask is enabled, you can disable emulation when opening the menus");
        }


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_allow_background_windows,NULL,
            "~~Background windows","Ventanas en ~~background","Finestres a ~~background");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_allow_background_windows ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'b');
        menu_add_item_menu_tooltip(array_menu_common,"You can allow some menu windows to be put on the background. See Help-> Background Windows Help for more info");
        menu_add_item_menu_ayuda(array_menu_common,"You can allow some menu windows to be put on the background. See Help-> Background Windows Help for more info");


        if (menu_allow_background_windows && menu_multitarea) {
           menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_allow_background_windows_always_force,NULL,
            "Even when menu closed","Incluso con menu cerrado","Inclús amb menu tancat");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c]  ",(always_force_overlay_visible_when_menu_closed ? 'X' : ' ') );
           menu_add_item_menu_tooltip(array_menu_common,"Shows background window even when menu closed");
           menu_add_item_menu_ayuda(array_menu_common,"Shows background window even when menu closed");
        }

                menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Help ---","--- Ayuda ---","--- Ajuda ---");

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_tooltip,NULL,"[%c] ~~Tooltips",(tooltip_enabled.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'t');
        menu_add_item_menu_tooltip(array_menu_common,"Enable or disable tooltips");
        menu_add_item_menu_ayuda(array_menu_common,"Enable or disable tooltips");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
            "First-use help","Ayuda de primer uso","Ajuda del primer ús");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_disable_first_aid.v==0 ? 'X' : ' ') );
        menu_add_item_menu_opcion_conmuta(array_menu_common,&menu_disable_first_aid);
        menu_add_item_menu_tooltip(array_menu_common,"First-use help");
        menu_add_item_menu_ayuda(array_menu_common,"Displays help messages the first time a feature is used.");


        if (menu_disable_first_aid.v==0) {

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_restore_first_aid,NULL,
                "    Restore all first-use messages","    Restaurar todos mens. de primer uso","    Restaurar tots miss. primer ús");
            menu_add_item_menu_tooltip(array_menu_common,"Restore first-use messages");
            menu_add_item_menu_ayuda(array_menu_common,"Restores all first-use help messages so they are displayed again.");
            menu_add_item_menu_es_avanzado(array_menu_common);

        }

        menu_add_item_menu_separator(array_menu_common);
        menu_add_item_menu_es_avanzado(array_menu_common);


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_apps,NULL,
            "Apps","Apps","Apps");
        menu_add_item_menu_tiene_submenu(array_menu_common);
        menu_add_item_menu_es_avanzado(array_menu_common);


        if (si_complete_video_driver() ) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_special_fx_settings,NULL,
                "Special FX","Efectos especiales","Efectes especials");
            menu_add_item_menu_tiene_submenu(array_menu_common);
            menu_add_item_menu_es_avanzado(array_menu_common);
        }

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_windows_features,NULL,
            "Window features","Características ventanas","Característiques finestres");
        menu_add_item_menu_tiene_submenu(array_menu_common);
        menu_add_item_menu_es_avanzado(array_menu_common);


        menu_add_item_menu_separator(array_menu_common);
        //menu_add_item_menu(array_menu_common,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu(&zxvision_settings_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "ZX Vision Settings","Opciones ZX Vision","Opcions ZX Vision" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_osd_settings_watermark(MENU_ITEM_PARAMETERS)
{
    if (screen_watermark_enabled.v==0) {
        //Ya se permite watermark con o sin realvideo
        //enable_rainbow();
        screen_watermark_enabled.v=1;
    }

    else screen_watermark_enabled.v=0;
}

void menu_osd_settings_watermark_position(MENU_ITEM_PARAMETERS)
{
    screen_watermark_position++;
    if (screen_watermark_position>3) screen_watermark_position=0;
}

void menu_interface_show_splash_texts(MENU_ITEM_PARAMETERS)
{
    screen_show_splash_texts.v ^=1;
}

void menu_osd_settings_watermark_rotate_device_activity(MENU_ITEM_PARAMETERS)
{
    screen_watermark_rotate_colors_device_activity.v ^=1;
}

void menu_osd_settings_watermark_visibility(MENU_ITEM_PARAMETERS)
{
    screen_watermark_enabled_only_when_device_activity.v ^=1;
}



void menu_osd_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_osd_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {



    menu_add_item_menu_en_es_ca_inicial(&array_menu_osd_settings,MENU_OPCION_NORMAL,menu_interface_show_splash_texts,NULL,
        "~~Splash texts","Textos ~~splash","Textos ~~splash");
    menu_add_item_menu_prefijo_format(array_menu_osd_settings,"[%c] ",(screen_show_splash_texts.v ? 'X' : ' ' ) );
    menu_add_item_menu_tooltip(array_menu_osd_settings,"Show on display some splash texts, like display mode change or watches");
    menu_add_item_menu_ayuda(array_menu_osd_settings,"Show on display some splash texts, like display mode change or watches");
    menu_add_item_menu_shortcut(array_menu_osd_settings,'s');

    menu_add_item_menu_separator(array_menu_osd_settings);

    menu_add_item_menu_en_es_ca(array_menu_osd_settings,MENU_OPCION_NORMAL,NULL,NULL,
        "--- Watermark ---","--- Marca de agua ---","--- Marca d'aigüa ---");

    menu_add_item_menu_en_es_ca(array_menu_osd_settings,MENU_OPCION_NORMAL,menu_osd_settings_watermark,NULL,
        "Enabled","Activado","Activat");
    menu_add_item_menu_prefijo_format(array_menu_osd_settings,"[%c] ",(screen_watermark_enabled.v ? 'X' : ' ' ) );
    menu_add_item_menu_tooltip(array_menu_osd_settings,"Adds a watermark to the display");
    menu_add_item_menu_ayuda(array_menu_osd_settings,"Adds a watermark to the display. May produce flickering if not enabled realvideo. If using reduce window setting, it will be forced enabled");


    menu_add_item_menu_en_es_ca(array_menu_osd_settings,MENU_OPCION_NORMAL,menu_osd_settings_watermark_visibility,NULL,
        "Visibility","Visibilidad","Visibilitat");
    menu_add_item_menu_sufijo_format(array_menu_osd_settings," [%s]",(screen_watermark_enabled_only_when_device_activity.v ? "Device activity" : "Always") );
    menu_add_item_menu_prefijo_format(array_menu_osd_settings,"    ");
    menu_add_item_menu_tooltip(array_menu_osd_settings,"Tells if watermark is shown always or only when loading and saving");
    menu_add_item_menu_ayuda(array_menu_osd_settings,"Tells if watermark is shown always or only when loading and saving");

    menu_add_item_menu_en_es_ca(array_menu_osd_settings,MENU_OPCION_NORMAL,menu_osd_settings_watermark_rotate_device_activity,NULL,
        "Rotate colors on device act.","Rotar colores actividad disp","Rotar colors activitat disp");
    menu_add_item_menu_prefijo_format(array_menu_osd_settings,"[%c] ",(screen_watermark_rotate_colors_device_activity.v ? 'X' : ' ' ) );
    menu_add_item_menu_tooltip(array_menu_osd_settings,"Rotate colors when loading and saving");
    menu_add_item_menu_ayuda(array_menu_osd_settings,"Rotate colors when loading and saving");


    //Esta posicion afecta tanto al watermark normal como al forzado de 0.75
    menu_add_item_menu_en_es_ca(array_menu_osd_settings,MENU_OPCION_NORMAL,menu_osd_settings_watermark_position,NULL,
        "~~Position","~~Posición","~~Posició");
    menu_add_item_menu_sufijo_format(array_menu_osd_settings," [%d]",screen_watermark_position);
    menu_add_item_menu_prefijo_format(array_menu_osd_settings,"    ");
    menu_add_item_menu_shortcut(array_menu_osd_settings,'p');


    menu_add_item_menu_separator(array_menu_osd_settings);

    menu_add_ESC_item(array_menu_osd_settings);

    retorno_menu=menu_dibuja_menu(&osd_settings_opcion_seleccionada,&item_seleccionado,array_menu_osd_settings,
        "OSD Settings","Opciones OSD","Opcions OSD");


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                    //printf ("actuamos por funcion\n");
                    item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
    }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_tool_path(char *tool_path,char *name)
{

    char *filtros[2];

    filtros[0]="";
    filtros[1]=0;

    char buffer_tool_path[PATH_MAX];

    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de la tool

    char directorio[PATH_MAX];
    util_get_dir(tool_path,directorio);
    debug_printf (VERBOSE_INFO,"Last directory: %s",directorio);

    //cambiamos a ese directorio, siempre que no sea nulo
    if (directorio[0]!=0) {
        debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
        zvfs_chdir(directorio);
    }


    int ret;

    char ventana_titulo[40];
    sprintf (ventana_titulo,"Select %s tool",name);

    ret=menu_filesel(ventana_titulo,filtros,buffer_tool_path);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);


    if (ret==1) {
        sprintf (tool_path,"%s",buffer_tool_path);
    }

}


void menu_external_tool_sox(MENU_ITEM_PARAMETERS)
{
    menu_tool_path(external_tool_sox,"sox");
}

/*void menu_external_tool_unzip(MENU_ITEM_PARAMETERS)
{
    menu_tool_path(external_tool_unzip,"unzip");
}*/

void menu_external_tool_gunzip(MENU_ITEM_PARAMETERS)
{
    menu_tool_path(external_tool_gunzip,"gunzip");
}

void menu_external_tool_tar(MENU_ITEM_PARAMETERS)
{
    menu_tool_path(external_tool_tar,"tar");
}

void menu_external_tool_unrar(MENU_ITEM_PARAMETERS)
{
    menu_tool_path(external_tool_unrar,"unrar");
}



void menu_external_tools_config(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_external_tools_config;
    menu_item item_seleccionado;
    int retorno_menu;


    char string_sox[20];
    //char string_unzip[20];
    char string_gunzip[20];
    char string_tar[20];
    char string_unrar[20];


    do {

        menu_tape_settings_trunc_name(external_tool_sox,string_sox,20);
        //menu_tape_settings_trunc_name(external_tool_unzip,string_unzip,20);
        menu_tape_settings_trunc_name(external_tool_gunzip,string_gunzip,20);
        menu_tape_settings_trunc_name(external_tool_tar,string_tar,20);
        menu_tape_settings_trunc_name(external_tool_unrar,string_unrar,20);

        menu_add_item_menu_inicial_format(&array_menu_external_tools_config,MENU_OPCION_NORMAL,menu_external_tool_sox,NULL,"~~Sox    [%s]",string_sox);
        menu_add_item_menu_shortcut(array_menu_external_tools_config,'s');
        menu_add_item_menu_tooltip(array_menu_external_tools_config,"Change Sox Path");
        menu_add_item_menu_ayuda(array_menu_external_tools_config,"Change Sox Path. Path can not include spaces");


        /*menu_add_item_menu_format(array_menu_external_tools_config,MENU_OPCION_NORMAL,menu_external_tool_unzip,NULL,"Un~~zip [%s]",string_unzip);
        menu_add_item_menu_shortcut(array_menu_external_tools_config,'z');
        menu_add_item_menu_tooltip(array_menu_external_tools_config,"Change Unzip Path");
        menu_add_item_menu_ayuda(array_menu_external_tools_config,"Change Unzip Path. Path can not include spaces");*/



        menu_add_item_menu_format(array_menu_external_tools_config,MENU_OPCION_NORMAL,menu_external_tool_gunzip,NULL,"~~Gunzip [%s]",string_gunzip);
        menu_add_item_menu_shortcut(array_menu_external_tools_config,'g');
        menu_add_item_menu_tooltip(array_menu_external_tools_config,"Change Gunzip Path");
        menu_add_item_menu_ayuda(array_menu_external_tools_config,"Change Gunzip Path. Path can not include spaces");



        menu_add_item_menu_format(array_menu_external_tools_config,MENU_OPCION_NORMAL,menu_external_tool_tar,NULL,"~~Tar    [%s]",string_tar);
        menu_add_item_menu_shortcut(array_menu_external_tools_config,'t');
        menu_add_item_menu_tooltip(array_menu_external_tools_config,"Change Tar Path");
        menu_add_item_menu_ayuda(array_menu_external_tools_config,"Change Tar Path. Path can not include spaces");


        menu_add_item_menu_format(array_menu_external_tools_config,MENU_OPCION_NORMAL,menu_external_tool_unrar,NULL,"Un~~rar  [%s]",string_unrar);
        menu_add_item_menu_shortcut(array_menu_external_tools_config,'r');
        menu_add_item_menu_tooltip(array_menu_external_tools_config,"Change Unrar Path");
        menu_add_item_menu_ayuda(array_menu_external_tools_config,"Change Unrar Path. Path can not include spaces");



        menu_add_item_menu_separator(array_menu_external_tools_config);
        //menu_add_item_menu(array_menu_external_tools_config,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_external_tools_config);

        retorno_menu=menu_dibuja_menu(&external_tools_config_opcion_seleccionada,&item_seleccionado,array_menu_external_tools_config,
            "External tools paths","Rutas utilidades externas","Rutes utilitats externes" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);
            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}







void menu_debug_registers_console(MENU_ITEM_PARAMETERS) {
    debug_registers ^=1;
}

void menu_debug_configuration_stepover(MENU_ITEM_PARAMETERS)
{
    //debug_core_evitamos_inter.v ^=1;
    remote_debug_settings ^=32;
}


void menu_breakpoints_condition_behaviour(MENU_ITEM_PARAMETERS)
{
    debug_breakpoints_cond_behaviour.v ^=1;
}


void menu_debug_shows_invalid_opcode(MENU_ITEM_PARAMETERS)
{
    debug_shows_invalid_opcode.v ^=1;
}

void menu_debug_settings_show_fired_breakpoint(MENU_ITEM_PARAMETERS)
{
    debug_show_fired_breakpoints_type++;
    if (debug_show_fired_breakpoints_type==3) debug_show_fired_breakpoints_type=0;
}

void menu_debug_settings_show_screen(MENU_ITEM_PARAMETERS)
{
    debug_settings_show_screen.v ^=1;
}
void menu_debug_settings_show_scanline(MENU_ITEM_PARAMETERS)
{
    menu_debug_registers_if_showscan.v ^=1;
}




void menu_debug_verbose(MENU_ITEM_PARAMETERS)
{
    verbose_level++;
    if (verbose_level>4) verbose_level=0;
}

void menu_zesarux_zxi_hardware_debug_file(MENU_ITEM_PARAMETERS)
{

    char *filtros[2];

    filtros[0]="";
    filtros[1]=0;


    if (menu_filesel("Select Debug File",filtros,zesarux_zxi_hardware_debug_file)==1) {
        //Ver si archivo existe y preguntar
        if (si_existe_archivo(zesarux_zxi_hardware_debug_file)) {
            if (menu_confirm_yesno_texto("File exists","Append?")==0) {
                zesarux_zxi_hardware_debug_file[0]=0;
                return;
            }
        }

    }

    else zesarux_zxi_hardware_debug_file[0]=0;

}

void menu_hardware_debug_port(MENU_ITEM_PARAMETERS)
{
    hardware_debug_port.v ^=1;
}


void menu_debug_settings_dump_snap_panic(MENU_ITEM_PARAMETERS)
{
    debug_dump_zsf_on_cpu_panic.v ^=1;
}

void menu_debug_verbose_always_console(MENU_ITEM_PARAMETERS)
{
    debug_always_show_messages_in_console.v ^=1;
}

void menu_debug_settings_visualmem_grafico(MENU_ITEM_PARAMETERS)
{
    setting_mostrar_visualmem_grafico.v ^=1;
}

void menu_debug_unnamed_console_enable(MENU_ITEM_PARAMETERS)
{

    if (debug_unnamed_console_enabled.v) {
        debug_unnamed_console_end();
        debug_unnamed_console_enabled.v=0;
    }

    else {
        debug_unnamed_console_enabled.v=1;
        debug_unnamed_console_init();
    }

}

void menu_debug_settings_sourcecode_lprefix(MENU_ITEM_PARAMETERS)
{
    remote_debug_settings ^=4;
}

void menu_debug_settings_sourcecode_skipcols(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Skip Columns",&debug_load_source_code_skip_columns,3,+1,0,99,0);
}

void menu_debug_settings_max_history(MENU_ITEM_PARAMETERS)
{

    int max_items=cpu_history_get_max_size();

    int ret=menu_ventana_scanf_numero_enhanced("Maximum items",&max_items,9,+100000,1,CPU_HISTORY_MAX_ALLOWED_ELEMENTS,0);

    //Si pulsado ESC no cambiar nada
    if (ret<0) {
        //printf("Pulsado ESC\n");
        return;
    }

    //si no esta habilitado, solo cambiamos el valor sin rehacer el history
    if (cpu_history_enabled.v==0) {
        cpu_history_max_elements=max_items;
    }

    else {
        cpu_history_set_max_size(max_items);
    }
}

void menu_debug_settings_show_address_basic(MENU_ITEM_PARAMETERS)
{
    debug_view_basic_show_address.v ^=1;
}

void menu_debug_settings_show_fired_halt(MENU_ITEM_PARAMETERS)
{
    debug_settings_show_fired_halt.v ^=1;
}

void menu_debug_verbose_excludeinclude(MENU_ITEM_PARAMETERS)
{
    if (debug_mascara_modo_exclude_include==VERBOSE_MASK_CLASS_TYPE_EXCLUDE) {
        debug_mascara_modo_exclude_include=VERBOSE_MASK_CLASS_TYPE_INCLUDE;
    }
    else {
        debug_mascara_modo_exclude_include=VERBOSE_MASK_CLASS_TYPE_EXCLUDE;
    }

}

void menu_debug_verbose_filter_item(MENU_ITEM_PARAMETERS)
{
    //Obtener bit de mascara que vamos a cambiar
    int class_mask=debug_get_class_mask_value(valor_opcion);

    //Conmutar valor
    if (debug_mascara_modo_exclude_include==VERBOSE_MASK_CLASS_TYPE_EXCLUDE) {
        debug_mascara_clase_exclude ^= class_mask;
    }
    else {
        debug_mascara_clase_include ^= class_mask;
    }
}

void menu_debug_verbose_filter(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {
        //printf("debug_mascara_clase_include: %X\n",debug_mascara_clase_include);
        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        int valor_mascara_config=(debug_mascara_modo_exclude_include==VERBOSE_MASK_CLASS_TYPE_EXCLUDE ? debug_mascara_clase_exclude : debug_mascara_clase_include);


        int total_masks=debug_get_total_class_masks();
        int i;
        for (i=0;i<total_masks;i++) {
            int class_mask=debug_get_class_mask_value(i);

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_debug_verbose_filter_item,NULL,"[%c] %s",
                (valor_mascara_config & class_mask ? 'X' : ' '),
                debug_get_class_mask_name(i)
            );

            menu_add_item_menu_valor_opcion(array_menu_common,i);
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_no_title_lang(&debug_verbose_filter_opcion_seleccionada,&item_seleccionado,array_menu_common,"Filter mask");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_debug_settings_show_zones_beyond_sync(MENU_ITEM_PARAMETERS)
{
    menu_debug_show_zones_beyond_sync.v ^=1;
}

void menu_debug_step_over_rst8_plus_two(MENU_ITEM_PARAMETERS)
{
    debug_step_over_rst8_plus_two.v ^=1;
}

void menu_debug_show_timing_opcodes(MENU_ITEM_PARAMETERS)
{
    debug_show_timing_opcodes.v ^=1;
}

//menu debug settings
void menu_settings_debug(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_settings_debug;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


        char string_zesarux_zxi_hardware_debug_file_shown[18];

        menu_add_item_menu_inicial(&array_menu_settings_debug,"",MENU_OPCION_UNASSIGNED,NULL,NULL);


        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Source code ---","--- Código fuente ---","--- Codi Font ---");


        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_sourcecode_lprefix,NULL,
            "Source code \"L\" Prefix","Código fuente prefijo \"L\"","Codi font prefix \"L\"");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( remote_debug_settings & 4 ? ' ' : 'X') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Consider a L prefix when searching source code labels");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Consider a L prefix when searching source code labels");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_sourcecode_skipcols,NULL,
            "Source code skip columns","Código fuente saltar columnas","Codi font saltar columnes");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%d]",debug_load_source_code_skip_columns);
        menu_add_item_menu_prefijo(array_menu_settings_debug,"    ");
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Skip columns when searching for label from the beginning of line");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Skip columns when searching for label from the beginning of line");


        menu_add_item_menu_separator(array_menu_settings_debug);
        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Debug execution ---","--- Ejecución Debug ---","--- Execució Debug ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_configuration_stepover,NULL,
            "Step ~~over interrupt","Pas~~o a paso salta interrupción","Pas a pas salta interrupci~~ó");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",(remote_debug_settings&32 ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Avoid step to step or continuous execution of nmi or maskable interrupt routines on debug cpu menu");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Avoid step to step or continuous execution of nmi or maskable interrupt routines on debug cpu menu");
        menu_add_item_menu_shortcut(array_menu_settings_debug,'o');

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_screen,NULL,
            "Show display while debugging","Ver pantalla al debugar","Veure pantalla al debugar");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_settings_show_screen.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"It shows emulated screen on every key action on debug registers menu");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"It shows emulated screen on every key action on debug registers menu");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_scanline,NULL,
            "Show CRT beam while debugging","Ver electrón del CRT al debugar","Veure electró del CRT al debugar");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( menu_debug_registers_if_showscan.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Shows TV electron position when debugging, using a coloured line. Requires real video");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Shows TV electron position when debugging, using a coloured line. Requires real video");

        if (MACHINE_IS_ZX8081 && rainbow_enabled.v) {
            menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_zones_beyond_sync,NULL,
                "Highlight zones beyond sync","Destacar zonas mas alla de sync","Destacar zones mes enllà de sync");
            menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( menu_debug_show_zones_beyond_sync.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_debug,"Highlight zones beyond hsync or vsync in red color");
            menu_add_item_menu_ayuda(array_menu_settings_debug,"Highlight zones beyond hsync or vsync in red color");
        }


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_fired_halt,NULL,
                "Show on border fired Halt","Mostrar en border Halt ejecutado","Mostrar al border Halt executat");
            menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_settings_show_fired_halt.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_debug,"Shows on which scanline has been executed a Halt, inverting border color. Requires real video");
            menu_add_item_menu_ayuda(array_menu_settings_debug,"Shows on which scanline has been executed a Halt, inverting border color. Requires real video");
        }


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_step_over_rst8_plus_two,NULL,
                "Step Over RST8 +2","Step Over RST8 +2","Step Over RST8 +2");
            menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",
                (debug_step_over_rst8_plus_two.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_debug,"When step over RST 8, it will stop on PC+2");
            menu_add_item_menu_ayuda(array_menu_settings_debug,"When step over RST 8, it will stop on PC+2. "
                "Useful when debugging esxdos calls; following byte to RST 8 must be >=128. "
                "Note: when using esxdos handler, this is always the behaviour, no matter this setting"
            );
        }

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_show_timing_opcodes,NULL,
            "Show opcode timings","Mostrar tiempos opcodes","Veure temps opcodes");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",
            (debug_show_timing_opcodes.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Show timings of opcodes on Debug CPU window");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Show timings of opcodes on Debug CPU window");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_breakpoints_condition_behaviour,NULL,
            "~~Breakpoint behaviour","Comportamiento ~~Breakpoints","Comportament ~~Breakpoints");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%s]",(debug_breakpoints_cond_behaviour.v ? "On Change" : "Always") );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Indicates whether breakpoints are triggered always or only on change from false to true");
        menu_add_item_menu_ayuda(array_menu_settings_debug,
            "Indicates whether breakpoints are triggered always or only on change from false to true"
            HELP_MESSAGE_BREAKPOINT_PASS_COUNT_BEHAVIOUR
        );
        menu_add_item_menu_shortcut(array_menu_settings_debug,'b');


        char show_fired_breakpoint_type[30];
        if (debug_show_fired_breakpoints_type==0) strcpy(show_fired_breakpoint_type,"Always");
        else if (debug_show_fired_breakpoints_type==1) strcpy(show_fired_breakpoint_type,"NoPC");
        else strcpy(show_fired_breakpoint_type,"Never");																	//						   OnlyNonPC
                                                                                                                            //  01234567890123456789012345678901
        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_fired_breakpoint,NULL,
            "Show triggered breakpoints","Ver breakpoints disparados","Veure breakpoints disparats");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%s]",show_fired_breakpoint_type);
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Tells to show the breakpoint condition when it is fired");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Tells to show the breakpoint condition when it is fired. "
                                "Possible values:\n"
                                "Always: always shows the condition\n"
                                "NoPC: only shows conditions that are not like PC=XXXX\n"
                                "Never: never shows conditions\n" );


        menu_add_item_menu_separator(array_menu_settings_debug);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Debug windows ---","--- Ventanas Debug ---","--- Finestres Debug ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_show_address_basic,NULL,
            "Show address in View Basic","Ver dirección en Ver Basic","Veure adreça a Veure Basic");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_view_basic_show_address.v ? 'X' : ' ') );

        menu_add_item_menu_tooltip(array_menu_settings_debug,"Shows location address of every basic line on menu View Basic");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Shows location address of every basic line on menu View Basic");


        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, NULL,NULL,
            "Show decimal results in Watches","Ver resultados decimales en Watches","Veure resultats decimals a Watches");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_watches_show_decimal.v ? 'X' : ' ') );
        menu_add_item_menu_opcion_conmuta(array_menu_settings_debug,&debug_watches_show_decimal);

        menu_add_item_menu_tooltip(array_menu_settings_debug,"Shows results in decimal in window Watches");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Shows results in decimal in window Watches");

        if (si_complete_video_driver() ) {
            menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_settings_visualmem_grafico,NULL,
                "Visualmem type","Tipo Memoria Visual","Tipus Memoria Visual");
            menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
            menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%s]",(setting_mostrar_visualmem_grafico.v ? "Graphic" : "Text") );


            menu_add_item_menu_tooltip(array_menu_settings_debug,"Shows Visualmem menu with graphic or with text");
            menu_add_item_menu_ayuda(array_menu_settings_debug,"Shows Visualmem menu with graphic or with text");

        }

        menu_add_item_menu_separator(array_menu_settings_debug);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Debug messages ---","--- Mensajes Debug ---","--- Missatges Debug ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_verbose,NULL,
            "Verbose ~~level","Nive~~l Verbose","Nive~~ll Verbose");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%d]",verbose_level);
        menu_add_item_menu_shortcut(array_menu_settings_debug,'l');
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Verbose level for debug messages. Usually shown on terminal console or on debug console window");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Verbose level for debug messages. Usually shown on terminal console or on debug console window");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_verbose_excludeinclude,NULL,
            "Message filter","Filtro mensajes","Filtre missatges");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%s]",
            (debug_mascara_modo_exclude_include==VERBOSE_MASK_CLASS_TYPE_EXCLUDE ? "Exclude" : "Include") );
        menu_add_item_menu_shortcut(array_menu_settings_debug,'l');
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Filter type for debug messages");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Filter type for debug messages");

        int valor_mascara=(debug_mascara_modo_exclude_include==VERBOSE_MASK_CLASS_TYPE_EXCLUDE ? debug_mascara_clase_exclude : debug_mascara_clase_include);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_verbose_filter,NULL,
            "Filter mask","Máscara filtro","Màscara filtre");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%08X]",valor_mascara);
        menu_add_item_menu_shortcut(array_menu_settings_debug,'l');
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Filter mask for debug messages");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Filter mask for debug messages");



        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_unnamed_console_enable,NULL,
            "Debug console window","Ventana de consola depuración","Finestra de consola depuració");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_unnamed_console_enabled.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Enables debug console window, it will be visible on Debug->Debug console menu");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Enables debug console window, it will be visible on Debug->Debug console menu. "
            "There it shows the same messages as the ones shown on terminal console");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_verbose_always_console,NULL,
            "Always log debug to terminal","Siempre mostrar debug a terminal","Sempre mostrar debug a terminal");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_always_show_messages_in_console.v ? 'X' : ' ') );

        menu_add_item_menu_tooltip(array_menu_settings_debug,"Always show messages in terminal console (using simple printf) additionally to the default video driver");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Always show messages in terminal console (using simple printf) additionally to the default video driver. Interesting in some cases as curses, aa or caca video drivers");





        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_registers_console,NULL,
            "View r~~egisters in terminal","Ver r~~egistros en terminal","Veure r~~egistres a la terminal");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",(debug_registers==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_debug,'e');

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_debug_shows_invalid_opcode,NULL,
            "Show ~~invalid opcodes","Mostrar opcodes ~~inválidos","Mostrar opcodes ~~invàlids");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",(debug_shows_invalid_opcode.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_settings_debug,'i');
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Show which opcodes are invalid (considering ED, DD, FD prefixes)");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Show which opcodes are invalid (considering ED, DD, FD prefixes). "
                                "A message will be shown on console, when verbose level is 2 or higher");

        menu_add_item_menu_separator(array_menu_settings_debug);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Execution behaviour ---","--- Comportamiento de la ejecución ---","--- Comportament de l'execució ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_dump_snap_panic,NULL,
            "Dump snapshot on panic","Volcar snapshot cuando panic","Volcar snapshot quan panic");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",( debug_dump_zsf_on_cpu_panic.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"Dump .zsf snapshot when a cpu panic is fired");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"Dump .zsf snapshot when a cpu panic is fired");

        char ayuda_leyenda[32*10]; // para 10 lineas de ayuda, mas que suficiente
        sprintf(ayuda_leyenda,"Maximum items allowed on cpu history feature. Each item uses %d bytes of memory",CPU_HISTORY_REGISTERS_SIZE);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_debug_settings_max_history,NULL,
            "Max CPU history items","Max items en historial de cpu","Max items a l'historial de cpu");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
        menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%d]",cpu_history_get_max_size() );
        menu_add_item_menu_tooltip(array_menu_settings_debug,ayuda_leyenda);
        menu_add_item_menu_ayuda(array_menu_settings_debug,ayuda_leyenda);



        menu_add_item_menu_separator(array_menu_settings_debug);

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Hardware Debug ---","--- Debug Hardware ---","--- Debug Hardware ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL, menu_hardware_debug_port,NULL,
            "Hardware ~~debug ports","Puertos ~~debug hardware","Ports ~~debug hardware");
        menu_add_item_menu_prefijo_format(array_menu_settings_debug,"[%c] ",(hardware_debug_port.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_debug,"If hardware debug ports are enabled");
        menu_add_item_menu_ayuda(array_menu_settings_debug,"These ports are used to interact with ZEsarUX, for example showing a ASCII character on console, read ZEsarUX version, etc. "
                                                        "Read file extras/docs/zesarux_zxi_registers.txt for more information");
        menu_add_item_menu_shortcut(array_menu_settings_debug,'d');


        if (hardware_debug_port.v) {
            menu_tape_settings_trunc_name(zesarux_zxi_hardware_debug_file,string_zesarux_zxi_hardware_debug_file_shown,18);
            menu_add_item_menu_en_es_ca(array_menu_settings_debug,MENU_OPCION_NORMAL,menu_zesarux_zxi_hardware_debug_file,NULL,
                "Byte ~~file","~~Fichero byte","~~Fitxer byte");
            menu_add_item_menu_prefijo_format(array_menu_settings_debug,"    ");
            menu_add_item_menu_sufijo_format(array_menu_settings_debug," [%s]",string_zesarux_zxi_hardware_debug_file_shown);
            menu_add_item_menu_tooltip(array_menu_settings_debug,"File used on using register 6 (HARDWARE_DEBUG_BYTE_FILE)");
            menu_add_item_menu_ayuda(array_menu_settings_debug,"File used on using register 6 (HARDWARE_DEBUG_BYTE_FILE)");
            menu_add_item_menu_shortcut(array_menu_settings_debug,'f');
        }



        menu_add_item_menu_separator(array_menu_settings_debug);
        //menu_add_item_menu(array_menu_settings_debug,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_settings_debug);

        menu_add_item_menu_index_full_path(array_menu_settings_debug,
            "Main Menu-> Settings-> Debug","Menú Principal-> Opciones-> Debug","Menú Principal-> Opcions-> Debug");

        retorno_menu=menu_dibuja_menu(&settings_debug_opcion_seleccionada,&item_seleccionado,array_menu_settings_debug,
            "Debug Settings","Opciones Debug","Opcions Debug" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


int num_menu_audio_driver;
int num_previo_menu_audio_driver;


//Determina cual es el audio driver actual
void menu_change_audio_driver_get(void)
{
        int i;
        for (i=0;i<num_audio_driver_array;i++) {
        //printf ("actual: %s buscado: %s indice: %d\n",audio_new_driver_name,audio_driver_array[i].driver_name,i);
                if (!strcmp(audio_new_driver_name,audio_driver_array[i].driver_name)) {
                        num_menu_audio_driver=i;
                        num_previo_menu_audio_driver=i;
            return;
                }

        }

}


void menu_change_audio_driver_change(MENU_ITEM_PARAMETERS)
{
        num_menu_audio_driver++;
        if (num_menu_audio_driver==num_audio_driver_array) num_menu_audio_driver=0;
}

void menu_change_audio_driver_apply(MENU_ITEM_PARAMETERS)
{

    audio_end();

    int (*funcion_init) ();
    int (*funcion_set) ();

    funcion_init=audio_driver_array[num_menu_audio_driver].funcion_init;
    funcion_set=audio_driver_array[num_menu_audio_driver].funcion_set;
    if ( (funcion_init()) ==0) {
        funcion_set();
        menu_generic_message_splash("Apply Driver","OK. Driver applied");
        salir_todos_menus=1;
    }

    else {
        debug_printf(VERBOSE_ERR,"Can not set audio driver. Restoring to previous driver %s",audio_new_driver_name);
        menu_change_audio_driver_get();

        //Restaurar audio driver
        funcion_init=audio_driver_array[num_previo_menu_audio_driver].funcion_init;
        funcion_set=audio_driver_array[num_previo_menu_audio_driver].funcion_set;

        funcion_init();
        funcion_set();
    }


    //Por si por ejemplo cambiamos a driver SDL, aparece timer SDL y se seleccionara si esta en auto
    timer_restart();


}


void menu_change_audio_driver(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_change_audio_driver;
        menu_item item_seleccionado;
        int retorno_menu;

           menu_change_audio_driver_get();

        do {

                menu_add_item_menu_inicial_format(&array_menu_change_audio_driver,MENU_OPCION_NORMAL,menu_change_audio_driver_change,NULL,"Audio Driver: %s",audio_driver_array[num_menu_audio_driver].driver_name );

                menu_add_item_menu_format(array_menu_change_audio_driver,MENU_OPCION_NORMAL,menu_change_audio_driver_apply,NULL,"Apply Driver" );

                menu_add_item_menu_separator(array_menu_change_audio_driver);
                //menu_add_item_menu(array_menu_change_audio_driver,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_change_audio_driver);

                retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&change_audio_driver_opcion_seleccionada,&item_seleccionado,array_menu_change_audio_driver,"Change Audio Driver" );



                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}






int menu_cond_ay_chip(void)
{
    return ay_chip_present.v;
}

int menu_cond_i8049_chip(void)
{
    return i8049_chip_present;
}







void menu_audio_beeper_real (MENU_ITEM_PARAMETERS)
{
    beeper_real_enabled ^=1;
}

void menu_audio_volume(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_dynamic("Volume in %",&audiovolume,4,+20,0,100,0);


}

void menu_audio_ay_chip(MENU_ITEM_PARAMETERS)
{
    ay_chip_present.v^=1;

    //temporal cargar la rom de qsound en ql si conviene
    //if (ay_chip_present.v && MACHINE_IS_QL) {
    //    qsound_load_rom();
    //}
}

void menu_audio_ay_chip_autoenable(MENU_ITEM_PARAMETERS)
{
    autoenable_ay_chip.v^=1;
}



void menu_audio_sound_zx8081(MENU_ITEM_PARAMETERS)
{
    zx8081_vsync_sound.v^=1;
}

void menu_audio_zx8081_detect_vsync_sound(MENU_ITEM_PARAMETERS)
{
    zx8081_detect_vsync_sound.v ^=1;
}





void menu_aofile_insert(MENU_ITEM_PARAMETERS)
{

    if (aofile_inserted.v==0) {
        init_aofile();

        //Si todo ha ido bien
        if (aofile_inserted.v) {
            menu_generic_message_format("File information","%s\n%s\n\n%s",
            last_message_helper_aofile_vofile_file_format,last_message_helper_aofile_vofile_bytes_minute_audio,last_message_helper_aofile_vofile_util);
        }

    }

        else if (aofile_inserted.v==1) {
                close_aofile();
        }

}

int menu_aofile_cond(void)
{
    if (aofilename!=NULL) return 1;
    else return 0;
}

void menu_aofile(MENU_ITEM_PARAMETERS)
{

    aofile_inserted.v=0;


    char *filtros[3];

#ifdef USE_SNDFILE
    filtros[0]="rwa";
    filtros[1]="wav";
    filtros[2]=0;
#else
    filtros[0]="rwa";
    filtros[1]=0;
#endif


    if (menu_filesel_save("Select Audio File",filtros,aofilename_file)==1) {

        if (si_existe_archivo(aofilename_file)) {

            if (menu_confirm_yesno_texto("File exists","Overwrite?")==0) {
                aofilename=NULL;
                return;
            }

        }

        aofilename=aofilename_file;

        menu_aofile_insert(0);


    }

    else {
        aofilename=NULL;
    }


}




/*void menu_audio_audiodac(MENU_ITEM_PARAMETERS)
{
    audiodac_enabled.v ^=1;
}*/

void menu_audio_audiodac_type(MENU_ITEM_PARAMETERS)
{

    audiodac_selected_type++;
    if (audiodac_selected_type==MAX_AUDIODAC_TYPES) {
        audiodac_selected_type=0;
    }

}

void menu_audio_audiodac_enable(MENU_ITEM_PARAMETERS)
{
    if (audiodac_enabled.v==0) {
        audiodac_enabled.v=1;
    }

    else {
        audiodac_enabled.v=0;
    }
}

void menu_audio_audiodac_set_port(MENU_ITEM_PARAMETERS)
{
    char string_port[4];

    sprintf (string_port,"%02XH",audiodac_types[MAX_AUDIODAC_TYPES-1].port);

    menu_ventana_scanf("Port Value",string_port,4);

    int valor_port=parse_string_to_number(string_port);

    if (valor_port<0 || valor_port>255) {
                    debug_printf (VERBOSE_ERR,"Invalid value %d",valor_port);
                    return;
    }

    audiodac_set_custom_port(valor_port);
    //audiodac_types[MAX_AUDIODAC_TYPES-1].port=valor_port;
    //audiodac_selected_type=MAX_AUDIODAC_TYPES-1;

}

void menu_audio_beeper(MENU_ITEM_PARAMETERS)
{
    beeper_enabled.v ^=1;
}

void menu_audio_change_ay_chips(MENU_ITEM_PARAMETERS)
{
    if (total_ay_chips==MAX_AY_CHIPS) total_ay_chips=1;
    else total_ay_chips++;

    ay_chip_selected=0;
}


/*
void menu_audio_ay_stereo_custom(MENU_ITEM_PARAMETERS)
{
    ay3_custom_stereo_A++;
    if (ay3_custom_stereo_A==3) {
        ay3_custom_stereo_A=2;

        ay3_custom_stereo_B++;
        if (ay3_custom_stereo_B==3) {
            ay3_custom_stereo_B=2;

            ay3_custom_stereo_C++;
            if (ay3_custom_stereo_C==3) {
                ay3_custom_stereo_A=0;
                ay3_custom_stereo_B=0;
                ay3_custom_stereo_C=0;
            }
        }
    }
}
*/



void menu_silence_detector(MENU_ITEM_PARAMETERS)
{
    silence_detector_setting.v ^=1;
}

void menu_audio_resample_1bit(MENU_ITEM_PARAMETERS)
{
    audio_resample_1bit.v ^=1;
}






void menu_onebitspeaker_intensive_cpu(MENU_ITEM_PARAMETERS)
{

    audioonebitspeaker_intensive_cpu_usage ^=1;

}

void menu_onebitspeaker_agudo_filtro(MENU_ITEM_PARAMETERS)
{
    audioonebitspeaker_agudo_filtro ^=1;
}

void menu_onebitspeaker_agudo_filtro_limite(MENU_ITEM_PARAMETERS)
{
    audioonebitspeaker_agudo_filtro_limite--;

    if (audioonebitspeaker_agudo_filtro_limite==0) audioonebitspeaker_agudo_filtro_limite=15;
}

void menu_onebitspeaker_tipo_speaker(MENU_ITEM_PARAMETERS)
{

    audio_end();

    if (audioonebitspeaker_tipo_altavoz==TIPO_ALTAVOZ_ONEBITSPEAKER_PCSPEAKER) {
        audioonebitspeaker_tipo_altavoz=TIPO_ALTAVOZ_ONEBITSPEAKER_RPI_GPIO;
    }
    else {
        audioonebitspeaker_tipo_altavoz=TIPO_ALTAVOZ_ONEBITSPEAKER_PCSPEAKER;
    }

    audio_init();
}



void menu_onebitspeaker_gpio_pin(MENU_ITEM_PARAMETERS)
{

    int valor=audioonebitspeaker_rpi_gpio_pin;

    menu_ventana_scanf_numero_enhanced("Raspberry GPIO Pin number",&valor,3,+1,0,99,0);

    audio_end();

    audioonebitspeaker_rpi_gpio_pin=valor;

    audio_init();
}

void menu_audio_i8049_chip_present(MENU_ITEM_PARAMETERS)
{
    i8049_chip_present ^= 1;
}

void menu_audio_general_sound_enable(MENU_ITEM_PARAMETERS)
{
    if (gs_enabled.v) gs_disable();
    else gs_enable();
}

void menu_audio_general_sound_mem(MENU_ITEM_PARAMETERS)
{
    /*
//3=128 kb
//7=256 kb
//15=512 kb
//31=1024 kb
z80_byte gs_memory_mapping_mask_pages=15;
    */

   //Desactivar y activar GS para que note el cambio de paginas
   gs_disable();


   gs_memory_mapping_mask_pages *=2;

   gs_memory_mapping_mask_pages |=1;

   if (gs_memory_mapping_mask_pages>31) gs_memory_mapping_mask_pages=3;

   //printf("mask page: %d\n",gs_memory_mapping_mask_pages);

   gs_enable();

}

void menu_audiosdl_callback_type(MENU_ITEM_PARAMETERS)
{
    audiosdl_use_new_callback.v ^=1;
}

void menu_audio_ace_mic(MENU_ITEM_PARAMETERS)
{
    ace_sound_mic.v ^=1;
}

void menu_audio_cpc_mic(MENU_ITEM_PARAMETERS)
{
    cpc_sound_cassette_out.v ^=1;
}

void menu_audio_msx_mic(MENU_ITEM_PARAMETERS)
{
    msx_sound_cassette_out.v ^=1;
}

void menu_audio_svi_mic(MENU_ITEM_PARAMETERS)
{
    svi_sound_cassette_out.v ^=1;
}

void menu_audio_qsound_chip_present(MENU_ITEM_PARAMETERS)
{
    if (ql_qsound_is_enabled) {
        ql_qsound_disable();
    }
    else {
        ql_qsound_enable();
    }
}

void menu_audio_qsound_rom_enabled(MENU_ITEM_PARAMETERS)
{
    ql_qsound_rom_enabled ^=1;

    qsound_load_rom();

}

void menu_audio_qsound_handle_traps(MENU_ITEM_PARAMETERS)
{
    ql_qsound_handle_traps ^=1;
}

void menu_audio_qsound_pia_enabled(MENU_ITEM_PARAMETERS)
{
    ql_qsound_pia_enabled ^=1;
}


void menu_qsound_rom(MENU_ITEM_PARAMETERS)
{
    char *filtros[2];

    filtros[0]="rom";
    filtros[1]=0;


    if (!menu_filesel("Select ROM File",filtros,qsound_rom_name)) {
        //Sale con ESC

        //dejar archivo por defecto
        qsound_rom_name[0]=0;
    }

    qsound_load_rom();
}

void menu_audio_beep_mic_mode(MENU_ITEM_PARAMETERS)
{
    beeper_mic_mixer_current_mode++;
    if (beeper_mic_mixer_current_mode>BEEPER_MIC_MIXER_ONLY_MIC) beeper_mic_mixer_current_mode=BEEPER_MIC_MIXER_NORMAL;
}

void menu_settings_audio(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_settings_audio;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        //hotkeys usadas: vuacpdrbfoilh

        menu_add_item_menu_inicial_format(&array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_volume,NULL,"    Output ~~Volume");
        menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"    Volumen de salida","    Volum de sortida");
        menu_add_item_menu_sufijo_format(array_menu_settings_audio," [%d%%]", audiovolume);
        menu_add_item_menu_shortcut(array_menu_settings_audio,'v');

        if (!MACHINE_IS_QL && sn_chip_present.v==0) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_ay_chip_autoenable,NULL,"A~~uto-enable AY Chip");
            menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"A~~uto-habilitar Chip AY","A~~uto-habilitar Xip AY");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ",(autoenable_ay_chip.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_audio,'u');
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable AY Chip automatically when it is needed");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"This option is usefor for example on Spectrum 48k games that uses AY Chip "
                        "and for some ZX80/81 games that also uses it (Bi-Pak ZON-X81, but not Quicksilva QS Sound board)");

            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_ay_chip,NULL,"~~AY Chip");
            menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Chip ~~AY","Xip ~~AY");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ", (ay_chip_present.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_audio,'a');
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable AY Chip on this machine");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"It enables the AY Chip for the machine, by activating the following hardware:\n"
                        "-Normal AY Chip for Spectrum\n"
                        "-Fuller audio box for Spectrum\n"
                        "-Quicksilva QS Sound board on ZX80/81\n"
                        "-Bi-Pak ZON-X81 Sound on ZX80/81\n"
                );




            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_change_ay_chips,menu_cond_ay_chip,"AY ~~Chips [%d] %s",total_ay_chips,
                (total_ay_chips>1 ? "(Turbosound)" : "") );
            menu_add_item_menu_prefijo(array_menu_settings_audio,"    ");
            menu_add_item_menu_shortcut(array_menu_settings_audio,'c');
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Total number of AY Chips");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Total number of AY Chips");
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);

        }

        else if (MACHINE_IS_QL) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_i8049_chip_present,NULL,"[%c] i8049 sound chip", (i8049_chip_present ? 'X' : ' '));
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_qsound_chip_present,NULL,"[%c] Qsound sound chip", (ql_qsound_is_enabled ? 'X' : ' '));

            if (ql_qsound_is_enabled) {
                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_ay_chip,NULL,"~~AY Chip");
                menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Chip ~~AY","Xip ~~AY");
                menu_add_item_menu_prefijo_format(array_menu_settings_audio," [%c] ", (ay_chip_present.v==1 ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable AY Chip on Qsound");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Enable AY Chip on Qsound");
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);

                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_qsound_rom_enabled,NULL," [%c] ROM",(ql_qsound_rom_enabled ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable Qsound ROM. Some games do not need it");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Enable Qsound ROM. Some games do not need it");
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);



                if (ql_qsound_rom_enabled) {
                    char string_qsound_rom_file_shown[16];
                    if (qsound_rom_name[0]==0) sprintf (string_qsound_rom_file_shown,"Default");
                    else menu_tape_settings_trunc_name(qsound_rom_name,string_qsound_rom_file_shown,16);

                    menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_qsound_rom,NULL,"ROM File: [%s]",string_qsound_rom_file_shown);
                    menu_add_item_menu_prefijo(array_menu_settings_audio,"     ");
                    menu_add_item_menu_tooltip(array_menu_settings_audio,"Qsound ROM");
                    menu_add_item_menu_ayuda(array_menu_settings_audio,"Qsound ROM");
                }


                menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_qsound_handle_traps,NULL,"Handle ROM traps","Interceptar llamadas a la ROM","Interceptar trucades a la ROM");
                menu_add_item_menu_prefijo_format(array_menu_settings_audio," [%c] ", (ql_qsound_handle_traps ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Handle ROM traps. PIA is not needed if you enable this");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Handle ROM traps. PIA is not needed if you enable this");
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);

                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_qsound_pia_enabled,NULL," [%c] PIA", (ql_qsound_pia_enabled ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Emulate PIA, like the real QSound card");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Emulate PIA, like the real QSound card");
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);
            }
        }



        menu_add_item_menu_separator(array_menu_settings_audio);

        if (!MACHINE_IS_ZX8081 && !MACHINE_IS_QL) {

            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_beeper,NULL,"[%c] Beepe~~r",(beeper_enabled.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_audio,'r');
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable or disable beeper output");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Enable or disable beeper output");

        }



        if (MACHINE_IS_ZX8081) {
            //sound on zx80/81

            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_zx8081_detect_vsync_sound,menu_cond_zx8081,"[%c] Detect VSYNC Sound",(zx8081_detect_vsync_sound.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Detect when vsync sound is played");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Detect when vsync sound is played");


            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_sound_zx8081,menu_cond_zx8081,"[%c] VSYNC Sound", (zx8081_vsync_sound.v==1 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Enables or disables VSYNC sound on ZX80 and ZX81");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"This method uses the VSYNC signal on the TV to make sound");


        }



        int mostrar_real_beeper=0;

        if (MACHINE_IS_ZX8081) {
            if (zx8081_vsync_sound.v) mostrar_real_beeper=1;
        }

        else {
            if (beeper_enabled.v) mostrar_real_beeper=1;
        }

        if (mostrar_real_beeper && !MACHINE_IS_QL) {

            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_beeper_real,NULL,"[%c] Real ~~Beeper",(beeper_real_enabled==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_audio,'b');
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Enable or disable Real Beeper enhanced sound. ");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Real beeper produces beeper sound more realistic but uses a bit more cpu. Needs beeper enabled (or vsync sound on zx80/81)");
        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_beep_mic_mode,NULL,"    Beeper & MIC mode: [%s]",get_beeper_mic_mixer_mode_string());
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Change Beeper & MIC behaviour");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Change Beeper & MIC behaviour. For example you can amplify the MIC output so you can hear the audio generated by a SAVE command");
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);
        }


        if (MACHINE_IS_ACE) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_ace_mic,NULL,
                "[%c] MIC sound",(ace_sound_mic.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Allow to hear MIC output");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Allow to hear MIC output");
        }

        if (MACHINE_IS_CPC) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_cpc_mic,NULL,
                "[%c] Cassette Out sound",(cpc_sound_cassette_out.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Allow to hear Cassette Out sound");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Allow to hear Cassette Out sound");
        }

        if (MACHINE_IS_MSX) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_msx_mic,NULL,
                "[%c] Cassette Out sound",(msx_sound_cassette_out.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Allow to hear Cassette Out sound");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Allow to hear Cassette Out sound");
        }

        if (MACHINE_IS_SVI) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_svi_mic,NULL,
                "[%c] Cassette Out sound",(svi_sound_cassette_out.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Allow to hear Cassette Out sound");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Allow to hear Cassette Out sound");
        }


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_separator(array_menu_settings_audio);
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);

            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_general_sound_enable,NULL,"[%c] General Sound", (gs_enabled.v ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);

            if (gs_enabled.v) {
                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_general_sound_mem,NULL,
                    "General Sound RAM [%4d KB]", (gs_memory_mapping_mask_pages+1)*32 );
                menu_add_item_menu_prefijo(array_menu_settings_audio,"    ");
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);
            }
        }



        //TBBLUE tiene su propio DAC
        if (MACHINE_IS_SPECTRUM && !MACHINE_IS_TBBLUE) {

            menu_add_item_menu_separator(array_menu_settings_audio);
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);

            char string_audiodac[32];

                if (audiodac_enabled.v) {
                    sprintf (string_audiodac,"%s",audiodac_types[audiodac_selected_type].name);
                }
                else {
                    strcpy(string_audiodac,"");
                }

                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_audiodac_enable,NULL,
                    "[%c] ~~DAC",(audiodac_enabled.v ? 'X' : ' ' ));
                menu_add_item_menu_shortcut(array_menu_settings_audio,'d');
                menu_add_item_menu_es_avanzado(array_menu_settings_audio);

                if (audiodac_enabled.v) {
                    menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_audiodac_type,NULL,
                        "    ~~DAC Type [%s]",string_audiodac);


                    menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_audiodac_set_port,NULL,
                        "DAC port [%02XH]",audiodac_types[audiodac_selected_type].port);
                    menu_add_item_menu_prefijo(array_menu_settings_audio,"    ");
                    menu_add_item_menu_es_avanzado(array_menu_settings_audio);
                }



        }






        menu_add_item_menu_separator(array_menu_settings_audio);
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);


        menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_silence_detector,NULL,"Si~~lence detector");
        menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Detector de silencio","Detector de silenci");
        menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ",(silence_detector_setting.v ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_settings_audio,'l');
        menu_add_item_menu_tooltip(array_menu_settings_audio,"Change this setting if you are listening some audio 'clicks'");
        menu_add_item_menu_ayuda(array_menu_settings_audio,"Change this setting if you are listening some audio 'clicks'");
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);

        menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audio_resample_1bit,NULL,"[%c] 1 bit filter",(audio_resample_1bit.v ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_audio,"Resample audio output to 1 bit only");
        menu_add_item_menu_ayuda(array_menu_settings_audio,"Resample audio output to 1 bit only");
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);

        menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,NULL,NULL,"[%c] Nagravision",(audio_nagra_effect.v ? 'X' : ' '));
        menu_add_item_menu_opcion_conmuta(array_menu_settings_audio,&audio_nagra_effect);
        menu_add_item_menu_tooltip(array_menu_settings_audio,"Nagravision audio effect");
        menu_add_item_menu_ayuda(array_menu_settings_audio,"Nagravision audio effect");
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);


        menu_add_item_menu_separator(array_menu_settings_audio);
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);

        char string_aofile_shown[10];
        menu_tape_settings_trunc_name(aofilename,string_aofile_shown,10);
        menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_aofile,NULL,"    Audio ~~out to file");
        menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"    Audio ~~out a archivo","    Audio ~~out a arxiu");
        menu_add_item_menu_sufijo_format(array_menu_settings_audio," [%s]",string_aofile_shown);
        menu_add_item_menu_shortcut(array_menu_settings_audio,'o');
        menu_add_item_menu_tooltip(array_menu_settings_audio,"Saves the generated sound to a file");
        menu_add_item_menu_ayuda(array_menu_settings_audio,"You can save .raw format and if compiled with sndfile, to .wav format. "
                    "You can see the file parameters on the console enabling verbose debug level to 2 minimum");
        menu_add_item_menu_add_flags(array_menu_settings_audio,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);


        if (menu_aofile_cond() ) {
            menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_aofile_insert,NULL,"Audio file ~~inserted");
            menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Archivo audio ~~insertado","Arxiu audio ~~insertat");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ",(aofile_inserted.v ? 'X' : ' ' ));
            menu_add_item_menu_shortcut(array_menu_settings_audio,'i');
            menu_add_item_menu_es_avanzado(array_menu_settings_audio);
        }


        menu_add_item_menu_separator(array_menu_settings_audio);
        menu_add_item_menu_es_avanzado(array_menu_settings_audio);

        menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_change_audio_driver,NULL,"Change Audio Driv~~er");
        menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Cambiar Driv~~er Audio","Canviar Driv~~er Audio");
        menu_add_item_menu_shortcut(array_menu_settings_audio,'e');
        //no decir que se cierre porque si no al pulsar en el audio driver, se cerraria
        //menu_add_item_menu_se_cerrara(array_menu_settings_audio);
        menu_add_item_menu_genera_ventana(array_menu_settings_audio);

        menu_add_item_menu_es_avanzado(array_menu_settings_audio);


        if (!strcmp(audio_new_driver_name,"sdl")) {
            menu_add_item_menu_separator(array_menu_settings_audio);
            menu_add_item_menu(array_menu_settings_audio,"--- Audio SDL settings ---",MENU_OPCION_SEPARADOR,NULL,NULL);

            menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_audiosdl_callback_type,NULL,
                "Callback Type","Tipo Callback","Tipus Callback");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%s] ",
                (audiosdl_use_new_callback.v ? "New" : "Old"));
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Use Old Callback or New. New Callback is usually better on Windows\n");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Use Old Callback or New. New Callback is usually better on Windows\n");

            menu_add_item_menu_separator(array_menu_settings_audio);

        }


        if (!strcmp(audio_new_driver_name,"onebitspeaker")) {
            menu_add_item_menu_separator(array_menu_settings_audio);
            menu_add_item_menu(array_menu_settings_audio,"--- One Bit Speaker settings ---",MENU_OPCION_SEPARADOR,NULL,NULL);

            menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_onebitspeaker_tipo_speaker,NULL,
                "Speaker Type","Tipo Speaker","Tipus Speaker");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%s] ",
                (audioonebitspeaker_tipo_altavoz==TIPO_ALTAVOZ_ONEBITSPEAKER_PCSPEAKER ? "PC Speaker" : "Raspberry GPIO"));

            if (audioonebitspeaker_tipo_altavoz==TIPO_ALTAVOZ_ONEBITSPEAKER_RPI_GPIO) {
                menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_onebitspeaker_gpio_pin,NULL,
                    "GPIO Pinout number","GPIO Pinout number","GPIO Pinout number");
                menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%d] ",audioonebitspeaker_rpi_gpio_pin);
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Which GPIO port is the speaker connected to");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Which GPIO port is the speaker connected to");
            }


            menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_onebitspeaker_intensive_cpu,NULL,
                "Improved sound","Sonido mejorado","So millorat");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ",(audioonebitspeaker_intensive_cpu_usage ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Improved sound but uses more cpu");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Improved sound but uses more cpu");


            menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_onebitspeaker_agudo_filtro,NULL,
                "Hi Freq filter","Hi Freq filtro","Hi Freq filtre");
            menu_add_item_menu_prefijo_format(array_menu_settings_audio,"[%c] ",(audioonebitspeaker_agudo_filtro ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_settings_audio,"Filter to avoid high frequency sounds");
            menu_add_item_menu_ayuda(array_menu_settings_audio,"Filter to avoid high frequency sounds");

            if (audioonebitspeaker_agudo_filtro) {
                menu_add_item_menu_en_es_ca(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_onebitspeaker_agudo_filtro_limite,NULL,
                "Limit","Límite","Límit");
                menu_add_item_menu_prefijo_format(array_menu_settings_audio," [%d Hz] ",
                    FRECUENCIA_CONSTANTE_NORMAL_SONIDO/2/audioonebitspeaker_agudo_filtro_limite);
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Any sound with a frequency higher than this will not be heard");
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Any sound with a frequency higher than this will not be heard");
            }

            menu_add_item_menu_separator(array_menu_settings_audio);

        }





                menu_add_item_menu_separator(array_menu_settings_audio);

                menu_add_item_menu_format(array_menu_settings_audio,MENU_OPCION_NORMAL,menu_direct_midi_output,audio_midi_available,"Audio Chip to ~~MIDI Output");
                menu_add_item_menu_spanish_catalan(array_menu_settings_audio,"Audio Chip a salida ~~MIDI","Audio Xip a sortida ~~MIDI");
                menu_add_item_menu_tooltip(array_menu_settings_audio,"Direct Audio Chip (AY, SN or i8049) music output to a real MIDI device. Supported on Linux, Mac and Windows. On Linux, needs alsa driver compiled.");



#ifdef COMPILE_ALSA

                menu_add_item_menu_ayuda(array_menu_settings_audio,"Direct Audio Chip music output to a real MIDI device. Supported on Linux, Mac and Windows. On Linux, needs alsa driver compiled.\n"
                    "On Linux you can simulate an external midi device by using timidity. If you have it installed, it may probably be running in memory as "
                    "an alsa sequencer client. If not, run it with the command line:\n"
                    "timidity -iA -Os -B2,8 -EFreverb=0\n"
                    "Running timidity that way, would probably require that you use another audio driver in ZEsarUX different than alsa, "
                    "unless you have alsa software mixing enabled"
                );

#else
                menu_add_item_menu_ayuda(array_menu_settings_audio,"Direct Audio Chip music output to a real MIDI device. Supported on Linux, Mac and Windows. On Linux, needs alsa driver compiled.");
#endif

                menu_add_item_menu_shortcut(array_menu_settings_audio,'m');
                menu_add_item_menu_tiene_submenu(array_menu_settings_audio);





        menu_add_item_menu_separator(array_menu_settings_audio);

        menu_add_ESC_item(array_menu_settings_audio);

        menu_add_item_menu_index_full_path(array_menu_settings_audio,
            "Main Menu-> Settings-> Hardware-> Audio","Menú Principal-> Opciones-> Hardware-> Audio","Menú Principal-> Opcions-> Hardware-> Audio");

        retorno_menu=menu_dibuja_menu(&settings_audio_opcion_seleccionada,&item_seleccionado,array_menu_settings_audio,
            "Audio Settings","Opciones Audio","Opcions Audio");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                    //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}




void menu_ula_disable_rom_paging(MENU_ITEM_PARAMETERS)
{
    ula_disabled_rom_paging.v ^=1;
}

void menu_ula_disable_ram_paging(MENU_ITEM_PARAMETERS)
{
        ula_disabled_ram_paging.v ^=1;
}


void menu_ula_databus_value(MENU_ITEM_PARAMETERS)
{
    int valor=ula_databus_value;
    if (menu_ventana_scanf_numero_enhanced("ULA Databus value",&valor,4,+1,0,255,1)>=0) {
        ula_databus_value=valor;
    }
}

void menu_ula_contend(MENU_ITEM_PARAMETERS)
{
    contend_enabled.v ^=1;

    inicializa_tabla_contend();

}


void menu_ula_late_timings(MENU_ITEM_PARAMETERS)
{
    ula_late_timings.v ^=1;
    inicializa_tabla_contend();
}


void menu_ula_im2_slow(MENU_ITEM_PARAMETERS)
{
        ula_im2_slow.v ^=1;
}


void menu_ula_pentagon_timing(MENU_ITEM_PARAMETERS)
{
    if (pentagon_timing.v) {
        contend_enabled.v=1;
        ula_disable_pentagon_timing();
    }

    else {
        contend_enabled.v=0;
        ula_enable_pentagon_timing();
    }


}


//Retorna 0 si ok
//Retorna -1 si no hay cambio de variable
//Modifica valor de variable
int menu_hardware_advanced_input_value(int minimum,int maximum,char *texto,int *variable)
{

    int variable_copia;
    variable_copia=*variable;

    menu_ventana_scanf_numero_enhanced(texto,&variable_copia,4,+1,minimum,maximum,1);

    if (variable_copia==(*variable)) {
        //printf("no hay cambios\n");
        return -1;
    }

    else {
        *variable=variable_copia;
        return 0;
    }



}

void menu_hardware_advanced_reload_display(void)
{

    screen_testados_linea=screen_total_borde_izquierdo/2+128+screen_total_borde_derecho/2+screen_invisible_borde_derecho/2;

    //Recalcular algunos valores cacheados
    recalcular_get_total_ancho_rainbow();
    recalcular_get_total_alto_rainbow();

    screen_set_video_params_indices();
    inicializa_tabla_contend();

    init_rainbow();
    init_cache_putpixel();
}



void menu_hardware_advanced_hidden_top_border(MENU_ITEM_PARAMETERS)
{
    int max,min;
    min=7;
    max=16;
    if (MACHINE_IS_PRISM) {
        min=32;
        max=45;
    }

    if (menu_hardware_advanced_input_value(min,max,"Hidden top Border",&screen_invisible_borde_superior)==0) {
        menu_hardware_advanced_reload_display();
    }
}

void menu_hardware_advanced_visible_top_border(MENU_ITEM_PARAMETERS)
{

    int max,min;
    min=32;
    max=56;
    if (MACHINE_IS_PRISM) {
        min=32;
        max=48;
    }

        if (menu_hardware_advanced_input_value(min,max,"Visible top Border",&screen_borde_superior)==0) {
                menu_hardware_advanced_reload_display();
        }
}

void menu_hardware_advanced_visible_bottom_border(MENU_ITEM_PARAMETERS)
{
    int max,min;
    min=48;
    max=56;
    if (MACHINE_IS_PRISM) {
        min=32;
                max=48;
        }



        if (menu_hardware_advanced_input_value(min,max,"Visible bottom Border",&screen_total_borde_inferior)==0) {
                menu_hardware_advanced_reload_display();
        }
}

void menu_hardware_advanced_borde_izquierdo(MENU_ITEM_PARAMETERS)
{

    int valor_pixeles;

    valor_pixeles=screen_total_borde_izquierdo/2;

        int max,min;
    min=12;
    max=24;
    if (MACHINE_IS_PRISM) {
                min=20;
        max=32;
    }

    if (menu_hardware_advanced_input_value(min,max,"Left Border TLength",&valor_pixeles)==0) {
        screen_total_borde_izquierdo=valor_pixeles*2;
         menu_hardware_advanced_reload_display();
        }
}

void menu_hardware_advanced_borde_derecho(MENU_ITEM_PARAMETERS)
{

        int valor_pixeles;

    valor_pixeles=screen_total_borde_derecho/2;

        int max,min;
    min=12;
        max=24;
    if (MACHINE_IS_PRISM) {
                min=20;
                max=32;
        }

        if (menu_hardware_advanced_input_value(min,max,"Right Border TLength",&valor_pixeles)==0) {
                screen_total_borde_derecho=valor_pixeles*2;
                 menu_hardware_advanced_reload_display();
        }
}

void menu_hardware_advanced_hidden_borde_derecho(MENU_ITEM_PARAMETERS)
{

        int valor_pixeles;

    valor_pixeles=screen_invisible_borde_derecho/2;

        int max,min;
    min=24;
    max=52;

    if (MACHINE_IS_PRISM) {
                min=60;
                max=79;
        }

        if (menu_hardware_advanced_input_value(min,max,"Right Hidden B.TLength",&valor_pixeles)==0) {
                screen_invisible_borde_derecho=valor_pixeles*2;
                 menu_hardware_advanced_reload_display();
        }
}


void menu_ula_advanced(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_advanced;
    menu_item item_seleccionado;
    int retorno_menu;
    do {
        menu_add_item_menu_en_es_ca_inicial(&array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_hidden_top_border,NULL,
            "Hidden Top Border","Borde Superior Oculto","Vora Superior Oculta");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%2d]",screen_invisible_borde_superior);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");

        menu_add_item_menu_en_es_ca(array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_visible_top_border,NULL,
            "Visible Top Border","Borde Superior Visible","Vora Superior Visible");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%d]",screen_borde_superior);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");

        menu_add_item_menu_en_es_ca(array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_visible_bottom_border,NULL,
            "Visible Bottom Border","Borde Inferior Visible","Vora Inferior Visible");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%d]",screen_total_borde_inferior);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");

        menu_add_item_menu_en_es_ca(array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_borde_izquierdo,NULL,
            "Left Border TLength","Borde Izquierdo TLongitud","Vora Esquerra TLongitut");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%d]",screen_total_borde_izquierdo/2);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");

        menu_add_item_menu_en_es_ca(array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_borde_derecho,NULL,
            "Right Border TLength","Borde Derecho TLongitud","Vora Dreta TLongitut");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%d]",screen_total_borde_derecho/2);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");

        menu_add_item_menu_en_es_ca(array_menu_hardware_advanced,MENU_OPCION_NORMAL,menu_hardware_advanced_hidden_borde_derecho,NULL,
            "Right Hidden B. TLength","B. Derecho Oculto TLongitud","V. Dreta Oculta TLongitut");
        menu_add_item_menu_sufijo_format(array_menu_hardware_advanced," [%d]",screen_invisible_borde_derecho/2);
        menu_add_item_menu_prefijo_format(array_menu_hardware_advanced,"    ");


        menu_add_item_menu_separator(array_menu_hardware_advanced);

        menu_add_item_menu_format(array_menu_hardware_advanced,MENU_OPCION_NORMAL,NULL,NULL,"Info:");
        menu_add_item_menu_format(array_menu_hardware_advanced,MENU_OPCION_NORMAL,NULL,NULL,"Total line TLength: %d",screen_testados_linea);
        menu_add_item_menu_format(array_menu_hardware_advanced,MENU_OPCION_NORMAL,NULL,NULL,"Total scanlines: %d",screen_scanlines);
        menu_add_item_menu_format(array_menu_hardware_advanced,MENU_OPCION_NORMAL,NULL,NULL,"Total T-states: %d",screen_testados_total);
        menu_add_item_menu_format(array_menu_hardware_advanced,MENU_OPCION_NORMAL,NULL,NULL,"Total Hz: %d",screen_testados_total*get_frequency_refresh_video() );

        menu_add_item_menu_separator(array_menu_hardware_advanced);
        //menu_add_item_menu(array_menu_hardware_advanced,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_hardware_advanced);

        retorno_menu=menu_dibuja_menu_no_title_lang(&hardware_advanced_opcion_seleccionada,&item_seleccionado,array_menu_hardware_advanced,"Advanced Timing Settings" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}



//menu ula settings
void menu_ula_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_ula_settings;
        menu_item item_seleccionado;
        int retorno_menu;
        do {


        menu_add_item_menu_inicial(&array_menu_ula_settings,"",MENU_OPCION_UNASSIGNED,NULL,NULL);


#ifdef EMULATE_CONTEND

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_late_timings,NULL,
                "ULA ~~timing","~~Temporización ULA","~~Temporització ULA");
            menu_add_item_menu_sufijo_format(array_menu_ula_settings," [%s]",(ula_late_timings.v ? "Late" : "Early"));
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_ula_settings,'t');
            menu_add_item_menu_tooltip(array_menu_ula_settings,"Use ULA early or late timings");
            menu_add_item_menu_ayuda(array_menu_ula_settings,"Late timings have the contended memory table start one t-state later");

            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_contend,NULL,
                "~~Contended memory","Memoria ~~Contended","Memoria ~~Contended");
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"[%c] ", (contend_enabled.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_ula_settings,'c');
            menu_add_item_menu_tooltip(array_menu_ula_settings,"Enable contended memory & ports emulation");
            menu_add_item_menu_ayuda(array_menu_ula_settings,"Contended memory & ports is the native way of some of the emulated machines");

        }

#endif

        if (MACHINE_IS_SPECTRUM) {

            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_im2_slow,NULL,
                "ULA IM2 s~~low","ULA IM2 ~~lenta","ULA IM2 ~~lenta");
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"[%c] ",(ula_im2_slow.v ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_ula_settings,'l');
            menu_add_item_menu_tooltip(array_menu_ula_settings,"Add one t-state when an IM2 is fired");
            menu_add_item_menu_ayuda(array_menu_ula_settings,"It improves visualization on some demos, like overscan, ula128 and scroll2017");
        }




        if (MACHINE_IS_SPECTRUM) {

            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_pentagon_timing,NULL,
                "~~Pentagon timing","Temporización ~~Pentagon","Temporització ~~Pentagon");
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"[%c] ",(pentagon_timing.v ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_ula_settings,'p');
            menu_add_item_menu_tooltip(array_menu_ula_settings,"Enable Pentagon timings");
            menu_add_item_menu_ayuda(array_menu_ula_settings,"Pentagon does not have contended memory/ports and have different display timings");

        }


        if (MACHINE_IS_SPECTRUM_128_P2_P2A_P3) {
            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_disable_rom_paging,NULL,
                "Allow ROM Paging","Permitir paginar ROM","Permetre Paginar ROM");
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"[%c] ",(ula_disabled_rom_paging.v==0 ? 'X' : ' '));

            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_disable_ram_paging,NULL,
                "Allow RAM Paging","Permitir paginar RAM","Permetre Paginar RAM");
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"[%c] ",(ula_disabled_ram_paging.v==0 ? 'X' : ' '));
        }

        //Para Jupiter Ace siempre retorno valor fijo 20H
        //Por cierto que este menu ULA no es visible en Jupiter Ace a dia de hoy, pero
        //por si acaso en un futuro es visible
        if (CPU_IS_Z80 && !MACHINE_IS_ACE) {
            menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_databus_value,NULL,
                "~~ULA Databus value","Valor ~~ULA Databus","Valor ~~ULA Databus");
            menu_add_item_menu_sufijo_format(array_menu_ula_settings," [%d]",ula_databus_value);
            menu_add_item_menu_prefijo_format(array_menu_ula_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_ula_settings,'u');
        }

        menu_add_item_menu_separator(array_menu_ula_settings);

        menu_add_item_menu_en_es_ca(array_menu_ula_settings,MENU_OPCION_NORMAL,menu_ula_advanced,menu_cond_realvideo,
            "~~Advanced timing settings","Ajustes ~~avanzados temporización","Ajustaments ~~avançats temporització");
        menu_add_item_menu_shortcut(array_menu_ula_settings,'a');
        menu_add_item_menu_tooltip(array_menu_ula_settings,"Advanced timing settings. Requires realvideo");
        menu_add_item_menu_ayuda(array_menu_ula_settings,"Change and view some timings for the machine. Requires realvideo");
        menu_add_item_menu_tiene_submenu(array_menu_ula_settings);


        menu_add_item_menu_separator(array_menu_ula_settings);
        //menu_add_item_menu(array_menu_ula_settings,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_ula_settings);

        menu_add_item_menu_index_full_path(array_menu_ula_settings,
            "Main Menu-> Settings-> Hardware-> ULA Settings",
            "Menú Principal-> Opciones-> Hardware-> Opciones ULA",
            "Menú Principal-> Opcions-> Hardware-> Opcions ULA");

        retorno_menu=menu_dibuja_menu(&ula_settings_opcion_seleccionada,&item_seleccionado,array_menu_ula_settings,
            "ULA Settings","Opciones ULA","Opcions ULA" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);



}



void menu_hardware_datagear_dma(MENU_ITEM_PARAMETERS)
{
    if (datagear_dma_emulation.v) datagear_dma_disable();
    else datagear_dma_enable();
}

void menu_hardware_kempston_mouse_sensibilidad(MENU_ITEM_PARAMETERS)
{
    //kempston_mouse_factor_sensibilidad++;
    //if (kempston_mouse_factor_sensibilidad==6) kempston_mouse_factor_sensibilidad=1;
    char titulo_ventana[33];
    sprintf (titulo_ventana,"Sensitivity (1-%d)",MAX_KMOUSE_SENSITIVITY);

    menu_hardware_advanced_input_value(1,MAX_KMOUSE_SENSITIVITY,titulo_ventana,&kempston_mouse_factor_sensibilidad);
}

void menu_tbblue_fast_boot_mode(MENU_ITEM_PARAMETERS)
{
    tbblue_fast_boot_mode.v ^=1;
}

void menu_tbblue_rtc_traps(MENU_ITEM_PARAMETERS)
{
    tbblue_use_rtc_traps ^=1;
}

void menu_hardware_tbblue_core_version(MENU_ITEM_PARAMETERS)
{
    char string_value[4];

    int valor;

    sprintf (string_value,"%d",tbblue_core_current_version_major);
    //Entre 0 y 255
    menu_ventana_scanf("Major",string_value,4);
    valor=parse_string_to_number(string_value);
    if (valor<0 || valor>255) {
        debug_printf (VERBOSE_ERR,"Invalid value");
        return;
    }

    tbblue_core_current_version_major=valor;


    sprintf (string_value,"%d",tbblue_core_current_version_minor);
    //Entre 0 y 15
    menu_ventana_scanf("Minor",string_value,3);
    valor=parse_string_to_number(string_value);
    if (valor<0 || valor>15) {
        debug_printf (VERBOSE_ERR,"Invalid value");
        return;
    }

    tbblue_core_current_version_minor=valor;

    sprintf (string_value,"%d",tbblue_core_current_version_subminor);
    //Entre 0 y 15
    menu_ventana_scanf("Subminor",string_value,3);
    valor=parse_string_to_number(string_value);
    if (valor<0 || valor>15) {
        debug_printf (VERBOSE_ERR,"Invalid value");
        return;
    }

    tbblue_core_current_version_subminor=valor;


}



void menu_hardware_joystick_fire_key(MENU_ITEM_PARAMETERS)
{

    int boton_fire=valor_opcion;


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    //Se empieza por la -1 (None)

    //int opcion_seleccionada=joystick_defined_key_fire+1;

    //if (boton_fire==1) opcion_seleccionada=joystick_defined_key_fire2+1;
    //else if (boton_fire==2) opcion_seleccionada=joystick_defined_key_fire3+1;
    //else if (boton_fire==3) opcion_seleccionada=joystick_defined_key_fire4+1;

    int opcion_seleccionada=joystick_defined_key_fire_array[boton_fire]+1;


    menu_add_item_menu_inicial(&array_menu_common,"None",MENU_OPCION_NORMAL,NULL,NULL);

    int i;

    for (i=0;i<JOYSTICK_KEY_FIRE_TOTAL;i++) {

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,joystick_defined_fire_texto[i]);

    }

    menu_add_item_menu_separator(array_menu_common);

    menu_add_ESC_item(array_menu_common);

    retorno_menu=menu_dibuja_menu_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Fire Key");



    if (retorno_menu==MENU_RETORNO_NORMAL && (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0) {
        //if (boton_fire==1) joystick_defined_key_fire2=opcion_seleccionada-1;
        //else if (boton_fire==2) joystick_defined_key_fire3=opcion_seleccionada-1;
        //else if (boton_fire==3) joystick_defined_key_fire4=opcion_seleccionada-1;
        //else joystick_defined_key_fire=opcion_seleccionada-1;

        joystick_defined_key_fire_array[boton_fire]=opcion_seleccionada-1;
    }

}



void menu_hardware_joystick(MENU_ITEM_PARAMETERS)
{


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    int opcion_seleccionada=joystick_emulation;


    menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

    int i;

    for (i=0;i<=JOYSTICK_TOTAL;i++) {

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,joystick_texto[i]);

    }

    menu_add_item_menu_separator(array_menu_common);

    menu_add_ESC_item(array_menu_common);

    retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Joystick");



    if (retorno_menu==MENU_RETORNO_NORMAL && (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0) {
        joystick_emulation=opcion_seleccionada;
        joystick_cycle_next_type_autofire();
        //Al volver de esta manera, hay que indicar al index_search que se "va atras" un menu
        //Esto ya se llama por defecto en gestion de menu, cuando se pulsa ESC o flecha atras,
        //pero en este caso, se sale con la aceptacion de la opcion, y no es ni ESC ni flecha atras
        //zxvision_index_delete_last_submenu_path();
    }

    //salir_todos_menus=1;

}

/*
void menu_hardware_lightgun(MENU_ITEM_PARAMETERS)
{

    lightgun_emulation_type++;
    if (lightgun_emulation_type==LIGHTGUN_TOTAL) lightgun_emulation_type=0;
}
*/

void menu_hardware_lightgun(MENU_ITEM_PARAMETERS)
{


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    int opcion_seleccionada=lightgun_emulation_type;


    menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

    int i;

    for (i=0;i<LIGHTGUN_TOTAL;i++) {

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,lightgun_types_list[i]);

    }

    menu_add_item_menu_separator(array_menu_common);

    menu_add_ESC_item(array_menu_common);

    retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Optical Input");

    //printf("salir_todos_menus despues de llamada a menu_dibuja_menu_dialogo_no_title_lang: %d\n",salir_todos_menus);

    if (retorno_menu==MENU_RETORNO_NORMAL && (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0) {
        lightgun_emulation_type=opcion_seleccionada;
        //Al volver de esta manera, hay que indicar al index_search que se "va atras" un menu
        //Esto ya se llama por defecto en gestion de menu, cuando se pulsa ESC o flecha atras,
        //pero en este caso, se sale con la aceptacion de la opcion, y no es ni ESC ni flecha atras
        //zxvision_index_delete_last_submenu_path();
    }

    //salir_todos_menus=1;

}

/*
void menu_hardware_lightgun_range_x(MENU_ITEM_PARAMETERS)
{
    if (lightgun_range_x>=512) lightgun_range_x=1;
    else {
        if (lightgun_range_x<32) lightgun_range_x *=2;
        else if (lightgun_range_x<100) lightgun_range_x +=5;
        else lightgun_range_x=lightgun_range_x+20;
    }
}
*/

/*
void menu_hardware_lightgun_range_y(MENU_ITEM_PARAMETERS)
{
    if (lightgun_range_y==64) lightgun_range_y=0;
    else {
        if (lightgun_range_y==0) lightgun_range_y++;
        else lightgun_range_y *=2;
    }
}
*/

/*
void menu_hardware_lightgun_y_offset(MENU_ITEM_PARAMETERS)
{
    if (lightgun_y_offset==32) lightgun_y_offset=0;
    else lightgun_y_offset +=4;
}
*/

/*
void menu_hardware_lightgun_solo_brillo(MENU_ITEM_PARAMETERS)
{
    lightgun_solo_brillo ^=1;
}
*/

/*
int menu_hardware_lightgun_aychip_cond(void)
{
    if (lightgun_emulation_type==MAGNUM_AUX) return 1;
    else return 0;
}
*/

void menu_hardware_autofire_enable(MENU_ITEM_PARAMETERS)
{
    if (joystick_autofire_frequency==0) joystick_autofire_frequency=1;

    else joystick_autofire_frequency=0;
}

void menu_hardware_autofire_frequency(MENU_ITEM_PARAMETERS)
{

    if (joystick_autofire_frequency==1) joystick_autofire_frequency=2;
    else if (joystick_autofire_frequency==2) joystick_autofire_frequency=5;
    else if (joystick_autofire_frequency==5) joystick_autofire_frequency=10;
    else if (joystick_autofire_frequency==10) joystick_autofire_frequency=25;
    else if (joystick_autofire_frequency==25) joystick_autofire_frequency=50;
    else joystick_autofire_frequency=1;
}

void menu_hardware_autoleftright(MENU_ITEM_PARAMETERS)
{
    if (joystick_autoleftright_frequency==1) joystick_autoleftright_frequency=2;
    else if (joystick_autoleftright_frequency==2) joystick_autoleftright_frequency=5;
    else if (joystick_autoleftright_frequency==5) joystick_autoleftright_frequency=10;
    else if (joystick_autoleftright_frequency==10) joystick_autoleftright_frequency=25;
    else if (joystick_autoleftright_frequency==25) joystick_autoleftright_frequency=50;

    else joystick_autoleftright_frequency=1;
}

void menu_hardware_kempston_mouse(MENU_ITEM_PARAMETERS)
{
    kempston_mouse_emulation.v ^=1;
}


int menu_hardware_realjoystick_cond(void)
{
    return realjoystick_present.v;
}





void menu_hardware_memory_refresh(MENU_ITEM_PARAMETERS)
{
    if (machine_emulate_memory_refresh==0) {
        set_peek_byte_function_ram_refresh();
        machine_emulate_memory_refresh=1;
    }

    else {
        reset_peek_byte_function_ram_refresh();
                machine_emulate_memory_refresh=0;
    }
}



int menu_cond_allow_write_rom(void)
{

    if (superupgrade_enabled.v) return 0;
    if (dandanator_enabled.v) return 0;
    if (kartusho_enabled.v) return 0;
    if (samram_enabled.v) return 0;
    if (ifrom_enabled.v) return 0;
    if (betadisk_enabled.v) return 0;

    if (MACHINE_IS_INVES) return 0;
    if (MACHINE_IS_SPECTRUM_16_48) return 1;
    if (MACHINE_IS_ZX8081) return 1;
    if (MACHINE_IS_ACE) return 1;
    if (MACHINE_IS_SAM) return 1;

    return 0;

}

void menu_hardware_allow_write_rom(MENU_ITEM_PARAMETERS)
{
    if (allow_write_rom.v) {
        reset_poke_byte_function_writerom();
                allow_write_rom.v=0;

    }

    else {
        set_poke_byte_function_writerom();
        allow_write_rom.v=1;
    }
}



void menu_hardware_memory_128k_multiplier(MENU_ITEM_PARAMETERS)
{

    z80_byte valor=mem128_multiplicador;

    if (valor==8) valor=1;
    else valor <<=1;

    mem_set_multiplicador_128(valor);
}

void menu_hardware_tbblue_ram(MENU_ITEM_PARAMETERS)
{
    if (tbblue_extra_512kb_blocks==3) tbblue_extra_512kb_blocks=0;
    else tbblue_extra_512kb_blocks++;
}

void menu_hardware_ql_ram(MENU_ITEM_PARAMETERS)
{

    int current_ram_kb=ql_get_current_ram_kb();

    int maxima_ram_kb=ql_get_maximum_ram_kb();

    int opcion=menu_simple_seven_choices("RAM size","Select:",
        "128 KB",
        "256 KB",
        "384 KB",
        "512 KB",
        "640 KB",
        "896 KB",
        "Custom");


    switch (opcion) {
        case 1:
            ql_set_memory_size(128);
        break;

        case 2:
            ql_set_memory_size(256);
        break;

        case 3:
            ql_set_memory_size(384);
        break;

        case 4:
            ql_set_memory_size(512);
        break;

        case 5:
            ql_set_memory_size(640);
        break;

        case 6:
            ql_set_memory_size(896);
        break;

        case 7:

            menu_ventana_scanf_numero_enhanced("RAM size (KB)",&current_ram_kb,5,+1,128,maxima_ram_kb,0);
            ql_set_memory_size(current_ram_kb);

        break;



    }

    //printf("ql_mem_limit=%d %XH\n",ql_mem_limit,ql_mem_limit);

}

void menu_hardware_ace_ramtop(MENU_ITEM_PARAMETERS)
{


        char string_ramtop[3];

        //int valor_antes_ramtop=((ramtop_ace-16383)/1024)+3;
                int valor_antes_ramtop=get_ram_ace();

    //printf ("ramtop: %d\n",valor_antes_ramtop);

        sprintf (string_ramtop,"%d",valor_antes_ramtop);


        menu_ventana_scanf("RAM? (3, 19, 35 or 51)",string_ramtop,3);

        int valor_leido_ramtop=parse_string_to_number(string_ramtop);

        //si mismo valor volver
        if (valor_leido_ramtop==valor_antes_ramtop) return;

    if (valor_leido_ramtop!=3 && valor_leido_ramtop!=19 && valor_leido_ramtop!=35 && valor_leido_ramtop!=51) {
        debug_printf (VERBOSE_ERR,"Invalid RAM value");
        return;
    }


    set_ace_ramtop(valor_leido_ramtop);
        reset_cpu();

}



void menu_hardware_zx8081_ramtop(MENU_ITEM_PARAMETERS)
{


        char string_ramtop[3];

    //int valor_antes_ramtop=(ramtop_zx8081-16383)/1024;
    int valor_antes_ramtop=zx8081_get_standard_ram();

        sprintf (string_ramtop,"%d",valor_antes_ramtop);


        menu_ventana_scanf("Standard RAM",string_ramtop,3);

        int valor_leido_ramtop=parse_string_to_number(string_ramtop);

    //si mismo valor volver
    if (valor_leido_ramtop==valor_antes_ramtop) return;


    if (valor_leido_ramtop>0 && valor_leido_ramtop<17) {
        set_zx8081_ramtop(valor_leido_ramtop);
        //ramtop_zx8081=16383+1024*valor_leido_ramtop;
        reset_cpu();
    }

}

void menu_hardware_zx8081_ram_in_8192(MENU_ITEM_PARAMETERS)
{
    ram_in_8192.v ^=1;
}

void menu_hardware_zx8081_ram_in_49152(MENU_ITEM_PARAMETERS)
{
        if (ram_in_49152.v==0) enable_ram_in_49152();
        else ram_in_49152.v=0;

}

void menu_hardware_zx8081_ram_in_32768(MENU_ITEM_PARAMETERS)
{

    if (ram_in_32768.v==0) enable_ram_in_32768();
    else {
        ram_in_32768.v=0;
        ram_in_49152.v=0;
    }

}




void menu_hardware_sam_ram(MENU_ITEM_PARAMETERS)
{
    if (sam_memoria_total_mascara==15) sam_memoria_total_mascara=31;
    else sam_memoria_total_mascara=15;
    sam_set_memory_pages();
}


void menu_hardware_inves_poke(MENU_ITEM_PARAMETERS)
{


    char string_poke[4];

    sprintf (string_poke,"%d",last_inves_low_ram_poke_menu);


    menu_ventana_scanf("Poke low RAM with",string_poke,4);

    last_inves_low_ram_poke_menu=parse_string_to_number(string_poke);

    modificado_border.v=1;

    poke_inves_rom(last_inves_low_ram_poke_menu);

}


int menu_inves_cond(void)
{
        if (MACHINE_IS_INVES) return 1;
        else return 0;
}


void menu_hardware_pcw_ram(MENU_ITEM_PARAMETERS)
{

    if (pcw_total_ram==2*1024*1024) pcw_total_ram=256*1024;
    else pcw_total_ram *=2;

}
//menu hardware settings
void menu_hardware_memory_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_hardware_memory_settings;
        menu_item item_seleccionado;
        int retorno_menu;
        do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_allow_write_rom,
            menu_cond_allow_write_rom,"Allow ~~write in ROM","Permitir ~~write en ROM","Permetre ~~write a ROM");
        menu_add_item_menu_prefijo_format(array_menu_hardware_memory_settings,"[%c] ",(allow_write_rom.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_hardware_memory_settings,'w');
        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"Allow write in ROM");
        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"Allow write in ROM. Only allowed on Spectrum 48k/16k models, ZX80, ZX81, Sam Coupe and Jupiter Ace (and not on Inves)");

        if (MACHINE_IS_SPECTRUM_128_P2_P2A_P3) {
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_memory_128k_multiplier,NULL,"RAM size [%4d KB]",128*mem128_multiplicador);
            menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"Allows setting more than 128k RAM on a 128k type machine");
            menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"Allows setting more than 128k RAM on a 128k type machine");
        }

        if (MACHINE_IS_TBBLUE) {
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_tbblue_ram,NULL,"RAM size [%d KB]",tbblue_get_current_ram() );
        }

        if (MACHINE_IS_PCW) {
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_pcw_ram,NULL,"RAM size [%d KB]",pcw_total_ram/1024 );
        }

        if (MACHINE_IS_QL) {
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_ql_ram,NULL,"RAM size [%d KB]",(ql_mem_limit+1)/1024-128 );
            menu_add_item_menu_genera_ventana(array_menu_hardware_memory_settings);
            menu_add_item_menu_se_cerrara(array_menu_hardware_memory_settings);
        }

        if (menu_cond_zx8081() ) {

                        //int ram_zx8081=(ramtop_zx8081-16383)/1024;
                                                int ram_zx8081=zx8081_get_standard_ram();
                        menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_zx8081_ramtop,menu_cond_zx8081,"    ZX80/81 Standard RAM [%d KB]",ram_zx8081);
                        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"Standard RAM for the ZX80/81");
                        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"Standard RAM for the ZX80/81");


                        menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_zx8081_ram_in_8192,menu_cond_zx8081,"[%c] ZX80/81 8K RAM in 2000H", (ram_in_8192.v ? 'X' : ' '));
                        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"8KB RAM at address 2000H");
                        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"8KB RAM at address 2000H. Used on some wrx games");

                        menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_zx8081_ram_in_32768,menu_cond_zx8081,"[%c] ZX80/81 16K RAM in 8000H", (ram_in_32768.v ? 'X' : ' '));
                        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"16KB RAM at address 8000H");
                        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"16KB RAM at address 8000H");
                        menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_zx8081_ram_in_49152,menu_cond_zx8081,"[%c] ZX80/81 16K RAM in C000H", (ram_in_49152.v ? 'X' : ' '));
                        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"16KB RAM at address C000H");
                        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"16KB RAM at address C000H. It requires the previous RAM at 8000H");


                }


        if (MACHINE_IS_SAM) {
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_sam_ram,NULL,"Sam Coupe RAM [%d KB]",get_sam_ram() );
        }


        if (MACHINE_IS_ACE) {
            //int ram_ace=((ramtop_ace-16383)/1024)+3;
            int ram_ace=get_ram_ace();
            menu_add_item_menu_format(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_ace_ramtop,NULL,"Jupiter Ace RAM [%d KB]",ram_ace);
        }



      if (MACHINE_IS_SPECTRUM_48) {
        menu_add_item_menu_en_es_ca(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_memory_refresh,NULL,
            "RAM Refresh emulation","Emulación Refresco RAM","Emulació Refresc RAM");
        menu_add_item_menu_prefijo_format(array_menu_hardware_memory_settings,"[%c] ", (machine_emulate_memory_refresh==1 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"Enable RAM R~~efresh emulation");
        menu_add_item_menu_shortcut(array_menu_hardware_memory_settings,'e');
        menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"RAM Refresh emulation consists, in a real Spectrum 48k, "
                        "to refresh the upper 32kb RAM using the R register. On a real Spectrum 48k, if you modify "
                        "the R register very fast, you can lose RAM contents.\n"
                        "This option emulates this behaviour, and sure you don't need to enable it on the 99.99 percent of the "
                        "situations ;) ");
        }


      if (MACHINE_IS_INVES) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_memory_settings,MENU_OPCION_NORMAL,menu_hardware_inves_poke,menu_inves_cond,
                "Poke Inves Low RAM","Pokear Inves RAM Baja","Pokear Inves RAM Baixa");
            menu_add_item_menu_tooltip(array_menu_hardware_memory_settings,"Poke Inves low RAM");
            menu_add_item_menu_ayuda(array_menu_hardware_memory_settings,"You can alter the way Inves work with ULA port (sound & border). "
                            "You change here the contents of the low (hidden) RAM of the Inves (addresses 0-16383). Choosing this option "
                            "is the same as poke at the whole low RAM addresses (0 until 16383). I suggest to poke with value 15 or 23 "
                            "on games that you can not hear well the music: Lemmings, ATV, Batman caped crusader...");

        }




        menu_add_item_menu_separator(array_menu_hardware_memory_settings);

        menu_add_ESC_item(array_menu_hardware_memory_settings);

        retorno_menu=menu_dibuja_menu_no_title_lang(&hardware_memory_settings_opcion_seleccionada,&item_seleccionado,array_menu_hardware_memory_settings,"Memory Settings" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}



void menu_hardware_rtc_offset(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_dynamic("Time zone",&ql_zx8032_rtc_timezone,4,+1,-12,+14,0);
}

void menu_hardware_rtc_use_pc(MENU_ITEM_PARAMETERS)
{
    ql_use_pc_realtime_clock ^=1;
}

void menu_hardware_rtc_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_hardware_rtc_use_pc,NULL,
            "Use PC real-time clock","Usar reloj en tiempo real del PC","Usar rellotge en temps real del PC");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(ql_use_pc_realtime_clock ? 'X' : ' ' ));

        if (ql_use_pc_realtime_clock) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_rtc_offset,NULL,"     Time zone [UTC%+03d:00]",
                ql_zx8032_rtc_timezone);
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> RTC","Menú Principal-> Opciones-> Hardware-> RTC","Menú Principal-> Opcions-> Hardware-> RTC");

        retorno_menu=menu_dibuja_menu(&hardware_rtc_settings_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "RTC","RTC","RTC" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_hardware_printers_zxprinter_enable(MENU_ITEM_PARAMETERS)
{
    zxprinter_enabled.v ^=1;

    if (zxprinter_enabled.v==0) {
            close_zxprinter_bitmap_file();
            close_zxprinter_ocr_file();
    }

}

int menu_hardware_zxprinter_cond(void)
{
    return zxprinter_enabled.v;
}

void menu_hardware_zxprinter_bitmapfile(MENU_ITEM_PARAMETERS)
{


    close_zxprinter_bitmap_file();

        char *filtros[3];

        filtros[0]="txt";
        filtros[1]="pbm";
        filtros[2]=0;


        if (menu_filesel_save("Select Bitmap File",filtros,zxprinter_bitmap_filename_buffer)==1) {
                //Ver si archivo existe y preguntar
                struct stat buf_stat;

                if (stat(zxprinter_bitmap_filename_buffer, &buf_stat)==0) {

                        if (menu_confirm_yesno_texto("File exists","Overwrite?")==0) return;

                }

                zxprinter_bitmap_filename=zxprinter_bitmap_filename_buffer;

        zxprinter_file_bitmap_init();


        }

//        else {
//		close_zxprinter_file();
//        }
}

void menu_hardware_zxprinter_ocrfile(MENU_ITEM_PARAMETERS)
{


        close_zxprinter_ocr_file();

        char *filtros[2];

        filtros[0]="txt";
        filtros[1]=0;


        if (menu_filesel_save("Select OCR File",filtros,zxprinter_ocr_filename_buffer)==1) {
                //Ver si archivo existe y preguntar
                struct stat buf_stat;

                if (stat(zxprinter_ocr_filename_buffer, &buf_stat)==0) {

                        if (menu_confirm_yesno_texto("File exists","Overwrite?")==0) return;

                }

                zxprinter_ocr_filename=zxprinter_ocr_filename_buffer;

                zxprinter_file_ocr_init();


        }

//        else {
//              close_zxprinter_file();
//        }
}


void menu_hardware_zxprinter_copy(MENU_ITEM_PARAMETERS)
{
        push_valor(reg_pc,PUSH_VALUE_TYPE_CALL);

    if (MACHINE_IS_SPECTRUM) {
            reg_pc=0x0eac;
    }

    if (MACHINE_IS_ZX81_TYPE) {
        reg_pc=0x0869;
    }


    if (menu_multitarea) zxvision_generic_message("COPY","OK. COPY executed");
    else zxvision_generic_message("COPY","Register PC set to the COPY routine. Return to the emulator to let the COPY routine to be run");


}



void menu_hardware_printers(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_printers;
    menu_item item_seleccionado;
    int retorno_menu;
    do {
                menu_add_item_menu_inicial_format(&array_menu_hardware_printers,MENU_OPCION_NORMAL,menu_hardware_printers_zxprinter_enable,NULL,"[%c] ZX Printer",(zxprinter_enabled.v==1 ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_hardware_printers,"Enables or disables ZX Printer emulation");
        menu_add_item_menu_ayuda(array_menu_hardware_printers,"You must set it to off when finishing printing to close generated files");

        char string_bitmapfile_shown[16];
        menu_tape_settings_trunc_name(zxprinter_bitmap_filename,string_bitmapfile_shown,16);

        menu_add_item_menu_en_es_ca(array_menu_hardware_printers,MENU_OPCION_NORMAL,menu_hardware_zxprinter_bitmapfile,
            menu_hardware_zxprinter_cond,"Bitmap file","Archivo bitmap","Arxiu bitmap");
        menu_add_item_menu_sufijo_format(array_menu_hardware_printers," [%s]",string_bitmapfile_shown);
        menu_add_item_menu_prefijo_format(array_menu_hardware_printers,"    ");
        menu_add_item_menu_add_flags(array_menu_hardware_printers,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_tooltip(array_menu_hardware_printers,"Sends printer output to image file");
        menu_add_item_menu_ayuda(array_menu_hardware_printers,"Printer output is saved to a image file. Supports pbm file format, and "
            "also supports text file, "
            "where every pixel is a character on text. "
            "It is recommended to close the image file when finishing printing, so its header is updated");


        char string_ocrfile_shown[19];
        menu_tape_settings_trunc_name(zxprinter_ocr_filename,string_ocrfile_shown,19);

        menu_add_item_menu_en_es_ca(array_menu_hardware_printers,MENU_OPCION_NORMAL,menu_hardware_zxprinter_ocrfile,
            menu_hardware_zxprinter_cond,"OCR file","Archivo OCR","Arxiu OCR");
        menu_add_item_menu_sufijo_format(array_menu_hardware_printers," [%s]",string_ocrfile_shown);
        menu_add_item_menu_prefijo_format(array_menu_hardware_printers,"    ");
        menu_add_item_menu_add_flags(array_menu_hardware_printers,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_tooltip(array_menu_hardware_printers,"Sends printer output to text file using OCR method");
        menu_add_item_menu_ayuda(array_menu_hardware_printers,"Printer output is saved to a text file using OCR method to guess text. "
            "If you cancel a printing with SHIFT+SPACE on Basic, you have to re-select the ocr file to reset some "
            "internal counters. If you don't do that, OCR will not work");


        menu_add_item_menu_en_es_ca(array_menu_hardware_printers,MENU_OPCION_NORMAL,menu_hardware_zxprinter_copy,
            menu_hardware_zxprinter_cond,"Run COPY routine","Ejecutar rutina COPY","Executar rutina COPY");
        menu_add_item_menu_prefijo_format(array_menu_hardware_printers,"    ");
        menu_add_item_menu_add_flags(array_menu_hardware_printers,MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_tooltip(array_menu_hardware_printers,"Runs ROM COPY routine");
        menu_add_item_menu_ayuda(array_menu_hardware_printers,"It calls ROM copy routine on Spectrum and ZX-81, like the COPY command on BASIC. \n"
            "I did not guarantee that the call will always work, because this function will probably "
            "use some structures and variables needed in BASIC and if you are running some game, maybe it "
            "has not these variables correct");



        menu_add_item_menu_separator(array_menu_hardware_printers);
        //menu_add_item_menu(array_menu_hardware_printers,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_hardware_printers);

        retorno_menu=menu_dibuja_menu_no_title_lang(&hardware_printers_opcion_seleccionada,&item_seleccionado,array_menu_hardware_printers,"Printer settings" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}








void menu_hardware_keyboard_issue(MENU_ITEM_PARAMETERS)
{
    keyboard_issue2.v^=1;
}

void menu_hardware_azerty(MENU_ITEM_PARAMETERS)
{
    azerty_keyboard_numbers_no_shift.v ^=1;
}


void menu_chloe_keyboard(MENU_ITEM_PARAMETERS)
{
    chloe_keyboard.v ^=1;
    scr_z88_cpc_load_keymap();
}

void menu_hardware_spectrum_keyboard_matrix_error(MENU_ITEM_PARAMETERS)
{
    keyboard_matrix_error.v ^=1;
}

void menu_hardware_recreated_keyboard(MENU_ITEM_PARAMETERS)
{
    recreated_zx_keyboard_support.v ^=1;
}

void menu_hardware_recreated_keyboard_also_on_menu(MENU_ITEM_PARAMETERS)
{
    if (recreated_zx_keyboard_support_also_on_menu.v==0) {
        if (!menu_confirm_yesno_texto("Recreated also on menu","Sure? Your normal keyboard won't work on menu")) {
            return;
        }
    }
    recreated_zx_keyboard_support_also_on_menu.v ^=1;
}

void menu_hardware_sdl_raw_read(MENU_ITEM_PARAMETERS)
{
    sdl_raw_keyboard_read.v ^=1;
}

int menu_hardware_keyboard_issue_cond(void)
{
    if (MACHINE_IS_SPECTRUM) return 1;
    return 0;
}

void menu_hardware_keymap_z88_cpc(MENU_ITEM_PARAMETERS) {
    //solo hay dos tipos
    z88_cpc_keymap_type ^=1;
    scr_z88_cpc_load_keymap();
}


void menu_hardware_redefine_keys_set_keys(MENU_ITEM_PARAMETERS)
{


        z80_byte tecla_original,tecla_redefinida;
    tecla_original=lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_original;
    tecla_redefinida=lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_redefinida;

        char buffer_caracter_original[2];
    char buffer_caracter_redefinida[2];

    if (tecla_original==0) {
        buffer_caracter_original[0]=0;
        buffer_caracter_redefinida[0]=0;
    }


    else {
        buffer_caracter_original[0]=(tecla_original>=32 && tecla_original <=127 ? tecla_original : '?');
        buffer_caracter_redefinida[0]=(tecla_redefinida>=32 && tecla_redefinida <=127 ? tecla_redefinida : '?');
    }

        buffer_caracter_original[1]=0;
        buffer_caracter_redefinida[1]=0;




        menu_ventana_scanf("Original key",buffer_caracter_original,2);
        tecla_original=buffer_caracter_original[0];

    if (tecla_original==0) {
        lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_original=0;
        return;
    }


        menu_ventana_scanf("Destination key",buffer_caracter_redefinida,2);
        tecla_redefinida=buffer_caracter_redefinida[0];

    if (tecla_redefinida==0) {
                lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_original=0;
                return;
        }


    lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_original=tecla_original;
    lista_teclas_redefinidas[hardware_redefine_keys_opcion_seleccionada].tecla_redefinida=tecla_redefinida;

}




void menu_hardware_redefine_keys(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_hardware_redefine_keys;
        menu_item item_seleccionado;
        int retorno_menu;
        do {

                char buffer_texto[40];

                int i;
                for (i=0;i<MAX_TECLAS_REDEFINIDAS;i++) {
                z80_byte tecla_original=lista_teclas_redefinidas[i].tecla_original;
                z80_byte tecla_redefinida=lista_teclas_redefinidas[i].tecla_redefinida;
                        if (tecla_original) {
                    sprintf(buffer_texto,"Key %c to %c",(tecla_original>=32 && tecla_original <=127 ? tecla_original : '?'),
                    (tecla_redefinida>=32 && tecla_redefinida <=127 ? tecla_redefinida : '?') );

                                }

                        else {
                                sprintf(buffer_texto,"Unused entry");
                        }



                        if (i==0) menu_add_item_menu_inicial_format(&array_menu_hardware_redefine_keys,MENU_OPCION_NORMAL,menu_hardware_redefine_keys_set_keys,NULL,buffer_texto);
                        else menu_add_item_menu_format(array_menu_hardware_redefine_keys,MENU_OPCION_NORMAL,menu_hardware_redefine_keys_set_keys,NULL,buffer_texto);


                        menu_add_item_menu_tooltip(array_menu_hardware_redefine_keys,"Redefine the key");
                        menu_add_item_menu_ayuda(array_menu_hardware_redefine_keys,"Indicates which key on the Spectrum keyboard is sent when "
                                                "pressed the original key");
                }



                menu_add_item_menu_separator(array_menu_hardware_redefine_keys);
                //menu_add_item_menu(array_menu_hardware_redefine_keys,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_hardware_redefine_keys);

                retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&hardware_redefine_keys_opcion_seleccionada,&item_seleccionado,array_menu_hardware_redefine_keys,"Redefine keys" );




if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}


void menu_hardware_keyboard_enter_return(MENU_ITEM_PARAMETERS)
{
    keyboard_swap_enter_return.v ^=1;
}


//menu keyboard settings
void menu_keyboard_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_keyboard_settings;
    menu_item item_seleccionado;
    int retorno_menu;
        do {

        menu_add_item_menu_inicial(&array_menu_keyboard_settings,"",MENU_OPCION_UNASSIGNED,NULL,NULL);




        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_keyboard_issue,
                menu_hardware_keyboard_issue_cond,"Keyboard ~~Issue","Teclado ~~Issue","Teclat ~~Issue");
            menu_add_item_menu_sufijo_format(array_menu_keyboard_settings," [%c]", (keyboard_issue2.v==1 ? '2' : '3'));
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_keyboard_settings,'i');
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Type of Spectrum keyboard emulated");
            menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Changes the way the Spectrum keyboard port returns its bit 6");
        }


        if (!strcmp(scr_new_driver_name,"xwindows")) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_azerty,NULL,
                "~~Azerty keyboard","Teclado ~~Azerty","Teclat ~~Azerty");
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c] ",(azerty_keyboard_numbers_no_shift.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_keyboard_settings,'a');
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Enables to use numeric keys on Azerty keyboard, without having to press Shift");
            menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Only used on xwindows driver by now. Enables to use numeric keys on Azerty keyboard, without having "
                        "to press Shift. Note we are referring to the numeric keys (up to letter A, Z, etc) and not to the numeric keypad.");
        }


        menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_recreated_keyboard,NULL,
            "ZX Recreated mode","Modo ZX Recreated","Mode ZX Recreated");
        menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c] ",(recreated_zx_keyboard_support.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Enables ZX Recreated mode. Press F1 to see details");
        menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Enables ZX Recreated mode. You have to consider the following:\n"
                        "- It supports Game Mode/Layer A on ZX Recreated. QWERTY mode/Layer B works like a normal keyboard\n"
                        "- You must use the ZX Recreated only on the machine emulated, not on the menu\n"
                        "- You must use your normal PC keyboard on the menu. Your normal PC keyboard will not work correctly out of the menu when this mode is enabled\n"
                        "- I can't distinguish between normal keyboard and ZX Recreated keyboard key press. "
                        "So if you enable ZX Recreated mode and press keys on your normal PC keyboard, out of the menu, will produce strange combination of keys. "
                        "If you press keys on the ZX Recreated on the menu, will produce strange combination of keys too. "

                        "On the other hand, if you have ZX Recreated mode disabled, and press keys on the ZX Recreated, will produce strange combination of keys too.\n"
                        "- If you use Mac OS X, you are probably using the Cocoa driver, so it will work only by enabling this setting\n"
                        "- If you use Linux, you should use the SDL1 or SDL2 video driver, and also enable the SDL Raw keyboard setting. "
                        "It won't work well using other video drivers (last row of keys will fail)\n"
                        "- If you use Windows, you are probably using the SDL1 or SDL2 video driver, so same behaviour as Linux: you must also enable the SDL Raw keyboard setting"
        );

        if (recreated_zx_keyboard_support.v) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_recreated_keyboard_also_on_menu,NULL,
                "Also on menu","También en menú","També al menú");
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c]  ",(recreated_zx_keyboard_support_also_on_menu.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Use ZX Recreated mode also on menu. Your normal PC keyboard won't work if you enable this mode");
            menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Use ZX Recreated mode also on menu. Your normal PC keyboard won't work if you enable this mode");
        }


        if (MACHINE_IS_PCW || MACHINE_IS_CPC) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_keyboard_enter_return,NULL,
                "Swap Enter - Return","Intercambiar Enter-Return","Intercanviar Enter-Return");
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c] ",(keyboard_swap_enter_return.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Swap keys Enter and Return, used on CPC and PCW");
            menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Swap keys Enter and Return, used on CPC and PCW");
        }



#ifdef COMPILE_SDL
        if (!strcmp(scr_new_driver_name,"sdl")) {
            menu_add_item_menu_format(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_sdl_raw_read,NULL,"[%c] SDL Raw keyboard",
                (sdl_raw_keyboard_read.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Read the keyboard using raw mode. Needed for ZX Recreated to work");
                menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Read the keyboard using raw mode. Needed for ZX Recreated to work");
        }
#endif


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_chloe_keyboard,NULL,
                "Chloe Keyboard","Teclado Chloe","Teclat Chloe");
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c] ",(chloe_keyboard.v ? 'X' : ' ') );
        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_spectrum_keyboard_matrix_error,NULL,
                "Speccy keyb. ~~ghosting","Speccy tecl. ~~ghosting","Speccy tecl. ~~ghosting");
            menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"[%c] ",(keyboard_matrix_error.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Enables real keyboard emulation, even with the keyboard matrix error");
            menu_add_item_menu_shortcut(array_menu_keyboard_settings,'g');
            menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Enables real keyboard emulation, even with the keyboard matrix error.\n"
                        "This is the error/feature that returns more key pressed than the real situation, for example, "
                        "pressing keys ASQ, will return ASQW. Using a pc keyboard is difficult to test that effect, because "
                        "that most of them can only read two or three keys pressed at a time. But using the on-screen keyboard "
                        "and also the Recreated Keyboard, you can test it");

        }

        if (MACHINE_IS_Z88 || MACHINE_IS_CPC || MACHINE_IS_PCW || chloe_keyboard.v || MACHINE_IS_SAM || MACHINE_IS_QL || MACHINE_IS_MSX || MACHINE_IS_SVI || MACHINE_IS_PCW)  {
            //keymap solo hace falta con xwindows y sdl. fbdev y cocoa siempre leen en raw como teclado english
            if (!strcmp(scr_new_driver_name,"xwindows")  || !strcmp(scr_new_driver_name,"sdl") ) {

                menu_add_item_menu_format(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_keymap_z88_cpc,NULL,"K~~eymap [%s]",realmachine_keymap_strings_types[z88_cpc_keymap_type]);

                menu_add_item_menu_shortcut(array_menu_keyboard_settings,'e');
                menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Keyboard Layout");
                menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Used on Z88, CPC, Sam, QL, MSX, SVI and Chloe machines, needed to map symbol keys. "
                        "You must indicate here which kind of physical keyboard you have. Your physical keyboard will "
                        "be mapped always to the English keyboard on the emulated machine, to the absolute positions of the keys. "
                        "You have two physical keyboard choices: Default (English) and Spanish"
                        "\n"
                        "Note: Seems Windows version need this setting (usually) to be set to Default (please don't ask me why)"
                        );
            }
        }


                menu_add_item_menu_separator(array_menu_keyboard_settings);

            //Redefine keys
        menu_add_item_menu_en_es_ca(array_menu_keyboard_settings,MENU_OPCION_NORMAL,menu_hardware_redefine_keys,NULL,
            "~~Redefine keys","~~Redefinir teclas","~~Redefinir tecles");
        menu_add_item_menu_prefijo_format(array_menu_keyboard_settings,"    ");
        menu_add_item_menu_shortcut(array_menu_keyboard_settings,'r');
        menu_add_item_menu_genera_ventana(array_menu_keyboard_settings);
        menu_add_item_menu_tooltip(array_menu_keyboard_settings,"Redefine one key to another");
        menu_add_item_menu_ayuda(array_menu_keyboard_settings,"Redefine one key to another");

        //realmente no es un submenu
        //menu_add_item_menu_tiene_submenu(array_menu_keyboard_settings);





                menu_add_item_menu_separator(array_menu_keyboard_settings);
        menu_add_ESC_item(array_menu_keyboard_settings);

                retorno_menu=menu_dibuja_menu_no_title_lang(&keyboard_settings_opcion_seleccionada,&item_seleccionado,array_menu_keyboard_settings,"Keyboard Settings" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}

void menu_hardware_settings_set_z88_clock(MENU_ITEM_PARAMETERS)
{
    z88_set_system_clock_to_z88();

    menu_generic_message_splash("Set Z88 clock","OK. Clock synchronized");
}

void menu_hardware_dinamic_sd1(MENU_ITEM_PARAMETERS)
{
    dinamic_sd1.v ^=1;
}

void menu_tbblue_board_id(MENU_ITEM_PARAMETERS)
{
    int opcion=menu_simple_four_choices("Next Board ID","Select one",
        "ZXN Issue 2, XC6SLX16-2FTG256","ZXN Issue 3, XC6SLX16-2FTG256","ZXN Issue 4, XC7A15T-1CSG324","ZXN Issue 5, XC7A35T-2CSG324");

    switch (opcion) {


        case 1:
            tbblue_board_id=0;
        break;

        case 2:
            tbblue_board_id=1;
        break;

        case 3:
            tbblue_board_id=2;
        break;

        case 4:
            tbblue_board_id=3;
        break;

    }

    salir_todos_menus=1;
}


void menu_tbblue_machine_id(MENU_ITEM_PARAMETERS)
{

/*
    menu_warn_message("Changing the machine id may show the Spectrum Next boot logo, which is NOT allowed. "
        "Please read the License file: https://gitlab.com/thesmog358/tbblue/blob/master/LICENSE.md");
*/

        menu_item *array_menu_tbblue_hardware_id;
        menu_item item_seleccionado;
        int retorno_menu;

        menu_add_item_menu_inicial(&array_menu_tbblue_hardware_id,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

                char buffer_texto[40];

                int i;
                int salir=0;
                for (i=0;i<=255 && !salir;i++) {

                    z80_byte machine_id=tbblue_machine_id_list[i].id;
                    if (machine_id==255) salir=1;
                    else {

                          sprintf (buffer_texto,"%02X %s",machine_id,tbblue_machine_id_list[i].nombre);

                        menu_add_item_menu_format(array_menu_tbblue_hardware_id,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

                        //Decir que no es custom
                        menu_add_item_menu_valor_opcion(array_menu_tbblue_hardware_id,0);

                        //Indicar la opcion seleccionada con el id actual
                        if (tbblue_machine_id==machine_id) menu_tbblue_hardware_id_opcion_seleccionada=i;
                    }

                }

                menu_add_item_menu_separator(array_menu_tbblue_hardware_id);

                menu_add_item_menu_format(array_menu_tbblue_hardware_id,MENU_OPCION_NORMAL,NULL,NULL,"Custom");
                //Decir que es custom
                menu_add_item_menu_valor_opcion(array_menu_tbblue_hardware_id,1);

                menu_add_item_menu_separator(array_menu_tbblue_hardware_id);
                //menu_add_item_menu(array_menu_tbblue_hardware_id,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_tbblue_hardware_id);

                retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&menu_tbblue_hardware_id_opcion_seleccionada,&item_seleccionado,array_menu_tbblue_hardware_id,"Next machine id" );




                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {

                    //Si se pulsa Enter
                    //Detectar si es la opcion de custom
                    if (item_seleccionado.valor_opcion) {
                        //permitir valores binarios
                        char string_valor[10];
                        sprintf (string_valor,"%d",tbblue_machine_id);

                        menu_ventana_scanf("ID?",string_valor,10);

                        tbblue_machine_id=parse_string_to_number(string_valor);

                    }

                    else {
                        tbblue_machine_id=tbblue_machine_id_list[menu_tbblue_hardware_id_opcion_seleccionada].id;
                    }



                }

                salir_todos_menus=1;

}


void menu_hardware_sms_swap_controls(MENU_ITEM_PARAMETERS)
{
    sms_swap_controls.v ^=1;
}

void menu_hardware_joystick_barato(MENU_ITEM_PARAMETERS)
{
    joystick_barato ^=1;
}

void menu_hardware_lightgun_scope(MENU_ITEM_PARAMETERS)
{
    lightgun_scope.v ^=1;

    //necesita real video
    enable_rainbow();

}

void menu_hardware_lightgun_vertical_threshold(MENU_ITEM_PARAMETERS)
{
    lightgun_vertical_threshold+=2;
    if (lightgun_vertical_threshold>10) lightgun_vertical_threshold=0;
}


void menu_settings_tv_line_period(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Max Line Period",&tv_max_line_period,3,+1,10,99,0,DEFAULT_TV_MAX_LINE_PERIOD);
}

void menu_settings_tv_max_lines(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Max Lines",&tv_max_lines,4,+1,200,399,0,DEFAULT_TV_MAX_LINES);
}


void menu_settings_tv_minimum_accepted_vsync(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Minimum vsync",&tv_minimum_accepted_vsync,4,+1,10,999,0,DEFAULT_TV_MINIMO_DURACION_VSYNC);
}

void menu_settings_tv_vsync_minimum_accepted_interval(MENU_ITEM_PARAMETERS)
{

    menu_ventana_scanf_numero_enhanced_default_dynamic("Minimum vsync interval",&tv_vsync_minimum_accepted_interval,4,+5,1,100,0,DEFAULT_TV_MINIMUM_VSYNC_ACCEPTED_INTERVAL);

}


void menu_display_interlace(MENU_ITEM_PARAMETERS)
{
    if (video_interlaced_mode.v) disable_interlace();
    else enable_interlace();
}


void menu_display_interlace_scanlines(MENU_ITEM_PARAMETERS)
{
    if (video_interlaced_scanlines.v) disable_scanlines();
    else enable_scanlines();
}

void menu_display_interlace_scanlines_aggressive(MENU_ITEM_PARAMETERS)
{
    video_interlaced_scanlines_aggressive.v ^=1;
}

void menu_display_lost_vsync(MENU_ITEM_PARAMETERS)
{
    simulate_lost_vsync.v ^=1;
}

void menu_display_lost_hsync(MENU_ITEM_PARAMETERS)
{
    simulate_lost_hsync.v ^=1;
}

void menu_settings_tv(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_display_interlace,menu_cond_realvideo,
            "~~Interlaced mode","Modo ~~Interlaced","Mode ~~Interlaced");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ", (video_interlaced_mode.v==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_common,'i');
        menu_add_item_menu_tooltip(array_menu_common,"Enable interlaced mode");
        menu_add_item_menu_ayuda(array_menu_common,"Interlaced mode draws the screen like the machine on a real TV: "
            "Every odd frame, odd lines on TV are drawn; every even frame, even lines on TV are drawn. It can be used "
            "to emulate twice the vertical resolution of the machine (384) or simulate different colours. "
            "This effect is only emulated with vertical zoom multiple of two: 2,4,6... etc");
        menu_add_item_menu_es_avanzado(array_menu_common);


        if (video_interlaced_mode.v) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_display_interlace_scanlines,NULL,"[%c] S~~canlines", (video_interlaced_scanlines.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_common,'c');
            menu_add_item_menu_tooltip(array_menu_common,"Enable scanlines on interlaced mode");
            menu_add_item_menu_ayuda(array_menu_common,"Scanlines draws odd lines a bit darker than even lines");
            menu_add_item_menu_es_avanzado(array_menu_common);

            if (video_interlaced_scanlines.v) {
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_display_interlace_scanlines_aggressive,NULL," [%c] Aggressive", (video_interlaced_scanlines_aggressive.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_common,"Scanline effect is more noticeable, odd lines are drawn black");
                menu_add_item_menu_ayuda(array_menu_common,"Scanline effect is more noticeable, odd lines are drawn black");
                menu_add_item_menu_es_avanzado(array_menu_common);
            }
        }


        if (MACHINE_IS_ZX8081) {
            menu_add_item_menu_separator(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_tv_max_lines,NULL,
                "Max Scanlines","Max Scanlines","Max Scanlines");
            menu_add_item_menu_prefijo(array_menu_common,"    ");
            menu_add_item_menu_sufijo_format(array_menu_common,": [%d]",tv_max_lines);
            menu_add_item_menu_tooltip(array_menu_common,"Maximum scanlines (counting even non visible scanlines)");
            menu_add_item_menu_ayuda(array_menu_common,"Maximum scanlines (counting even non visible scanlines)");
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_tv_line_period,NULL,
                "Max Scanline Period","Max Periodo de Scanline","Max Periode de Scanline");
            menu_add_item_menu_prefijo(array_menu_common,"    ");
            menu_add_item_menu_sufijo_format(array_menu_common,": [%d] microsec",tv_max_line_period);
            menu_add_item_menu_tooltip(array_menu_common,"Maximum scanline duration, in microseconds");
            menu_add_item_menu_ayuda(array_menu_common,"Maximum scanline duration, in microseconds");
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_tv_minimum_accepted_vsync,NULL,
                "Minimum vsync","Mínimo vsync","Mínim vsync");
            menu_add_item_menu_prefijo(array_menu_common,"    ");
            menu_add_item_menu_sufijo_format(array_menu_common,": [%d] microsec",tv_minimum_accepted_vsync);
            menu_add_item_menu_tooltip(array_menu_common,"Minimum accepted vsync length, in microseconds");
            menu_add_item_menu_ayuda(array_menu_common,"Minimum accepted vsync length, in microseconds");
            menu_add_item_menu_es_avanzado(array_menu_common);


            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_tv_vsync_minimum_accepted_interval,NULL,
                "Minimum vsync interval","Mínimo intervalo vsync","Mínim interval vsync");
            menu_add_item_menu_prefijo(array_menu_common,"    ");
            menu_add_item_menu_sufijo_format(array_menu_common,": [%3d %%]",tv_vsync_minimum_accepted_interval);
            menu_add_item_menu_tooltip(array_menu_common,"Minimum accepted vsync interval (in % of 20ms) between every vsync start");
            menu_add_item_menu_ayuda(array_menu_common,"Minimum accepted vsync interval (in % of 20ms) between every vsync start");
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_separator(array_menu_common);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_display_lost_vsync,NULL,
                "Simulate lost VSYNC","Simular pérdida de VSYNC","Simular pèrdua de VSYNC");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(simulate_lost_vsync.v==1 ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_display_lost_hsync,NULL,
                "Simulate lost HSYNC","Simular pérdida de HSYNC","Simular pèrdua de HSYNC");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(simulate_lost_hsync.v==1 ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_common);
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Harware-> TV","Menú Principal-> Opciones-> Hardware-> TV","Menú Principal-> Opcions-> Hardware-> TV");

        retorno_menu=menu_dibuja_menu(&settings_tv_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "TV Settings","Opciones TV","Opcions TV");


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_hardware_joystick_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
        do {

            menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);





        if (MACHINE_IS_SPECTRUM || MACHINE_IS_ZX8081 || MACHINE_IS_SAM || MACHINE_IS_CPC || MACHINE_IS_MSX || MACHINE_IS_SVI || MACHINE_IS_PCW) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_joystick,NULL,
                "Emulated ~~Joystick","~~Joystick emulado","~~Joystick emulat");
            menu_add_item_menu_prefijo_format(array_menu_common,"    ");
            menu_add_item_menu_sufijo_format(array_menu_common," [%s]",joystick_texto[joystick_emulation]);
            menu_add_item_menu_se_cerrara(array_menu_common);
            menu_add_item_menu_genera_ventana(array_menu_common);
            menu_add_item_menu_shortcut(array_menu_common,'j');
                    menu_add_item_menu_tooltip(array_menu_common,"Decide which joystick type is emulated");
                    menu_add_item_menu_ayuda(array_menu_common,"Joystick is emulated with:\n"
                    "-A real joystick connected to an USB port\n"
                    "-Cursor keys on the keyboard for the directions and Home key for fire"
            );
        }

        //Aunque no todas las máquinas tienen joystick, es importante que esta opción siempre aparezca
        //pues al activar una tecla como fire (por ejemplo right shift) hace que esa tecla ya no se comporte como right shift, sino solo fire
        //esto en Z88 podria ser critico, pues no funcionaria el right shift y ademas el usuario no podria reasignar el fire a home y dejar
        //right shift como right shift del Z88

        //Hasta 4 botones de fuego
        int i;
        for (i=0;i<4;i++) {

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_joystick_fire_key,NULL,
                "Fire key","Tecla disparo","Tecla foc");
            menu_add_item_menu_prefijo_format(array_menu_common,"    ");

            int indice_fire=joystick_defined_key_fire_array[i];

            //int indice_fire=joystick_defined_key_fire;

            //if (i==1) indice_fire=joystick_defined_key_fire2;
            //else if (i==2) indice_fire=joystick_defined_key_fire3;
            //else if (i==3) indice_fire=joystick_defined_key_fire4;

            if (indice_fire<0) menu_add_item_menu_sufijo_format(array_menu_common," %d [None]",i+1);
            else menu_add_item_menu_sufijo_format(array_menu_common," %d [%s]",i+1,joystick_defined_fire_texto[indice_fire]);
            menu_add_item_menu_valor_opcion(array_menu_common,i);
            menu_add_item_menu_tooltip(array_menu_common,"Define which key triggers the fire function for the joystick");
            menu_add_item_menu_ayuda(array_menu_common,"Define which key triggers the fire function for the joystick. "
                "Not all video drivers support reading all keys. Only kempston joystick allows more than one fire button");
        }

        if (MACHINE_IS_SMS) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_sms_swap_controls,NULL,
                "SMS swap controls","SMS intercambiar controles","SMS intercanviar controls");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",
                (sms_swap_controls.v ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_common,"Swap controls player 1 <-> player 2");
            menu_add_item_menu_ayuda(array_menu_common,"Swap controls player 1 <-> player 2");
            menu_add_item_menu_es_avanzado(array_menu_common);
        }


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_autofire_enable,NULL,
                "Joystick ~~Autofire","Joystick ~~Autodisparo","Joystick ~~Autofoc");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(joystick_autofire_frequency ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_common,'a');
        menu_add_item_menu_tooltip(array_menu_common,"Enable joystick autofire");
        menu_add_item_menu_ayuda(array_menu_common,"Enable joystick autofire");
        menu_add_item_menu_es_avanzado(array_menu_common);



        if (joystick_autofire_frequency) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_autofire_frequency,NULL,
            "Autofire frequency","Frecuencia Autodisparo","Freqüència Autofoc");
            menu_add_item_menu_prefijo_format(array_menu_common,"     ");
            menu_add_item_menu_sufijo_format(array_menu_common," [%d Hz]",50/joystick_autofire_frequency);
            menu_add_item_menu_tooltip(array_menu_common,"Frequency for the joystick autofire");
            menu_add_item_menu_ayuda(array_menu_common,"Times per second (Hz) the joystick fire is auto-switched from pressed to not pressed and viceversa. "
                                            "Autofire can only be enabled on Kempston, Fuller, Zebra and Mikrogen; Sinclair, Cursor, and OPQA can not have "
                                            "autofire because this function can interfiere with the menu (it might think a key is pressed)");
            menu_add_item_menu_es_avanzado(array_menu_common);
        }


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_autoleftright,NULL,
            "Joystick AutoLeftRight","Joystick AutoIzqDer","Joystick AutoEsqDreta");
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d Hz]",50/joystick_autoleftright_frequency);
        menu_add_item_menu_tooltip(array_menu_common,"You have to define a F-key or a button to trigger the action: JoyLeftRight");
        menu_add_item_menu_ayuda(array_menu_common,"You have to define a F-key or a button to trigger the action: JoyLeftRight");
        menu_add_item_menu_es_avanzado(array_menu_common);



        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_joystick_barato,NULL,
            "Cheap Joystick","Joystick Barato","Joystick Barat");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(joystick_barato ? 'X': ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Emulates a cheap device which puts values in the bus, affecting interrupts");
        menu_add_item_menu_ayuda(array_menu_common,"Emulates a cheap device which puts values in the bus, affecting interrupts. "
            "Usually cheap devices only check for IORQ signal but don't check for read signal so they put joystick value "
            "on any IORQ signal, even when an interrupt is triggered; so the interrupt vector is formed by I*256+value in the bus. "
            "Also, these devices check for A5=0 for kempston joystick (next address to execute after the interrupt), but I don't check A5.\n"
            "Some games/programs that will fail enabling this: Pussy.tap (ULAPlus/Timex demo by Miguel Angel Rodriguez Jodar), "
            "Simulador de raton (Antonio Bermudez, 1991, Microhobby), The Humans"
            );
        menu_add_item_menu_es_avanzado(array_menu_common);



        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware -> Joystick","Menú Principal-> Opciones-> Hardware -> Joystick","Menú Principal-> Opcions-> Hardware -> Joystick");

        retorno_menu=menu_dibuja_menu(&hardware_joystick_settings_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Joystick Settings","Opciones Joystick","Opcions Joystick" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}

void menu_hardware_settings_spectrum_next(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,menu_tbblue_fast_boot_mode,NULL,"[%c] Next fast boot mode",
        (tbblue_fast_boot_mode.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Boots tbblue directly to a 48 rom but with all the Next features enabled (except divmmc)");
        menu_add_item_menu_ayuda(array_menu_common,"Boots tbblue directly to a 48 rom but with all the Next features enabled (except divmmc)");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_tbblue_rtc_traps,NULL,"[%c] Next RTC traps",(tbblue_use_rtc_traps ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Allows RTC trap for NextOS ROM");
        menu_add_item_menu_ayuda(array_menu_common,"Allows RTC trap for NextOS ROM and any program that uses RTC.SYS");
        menu_add_item_menu_es_avanzado(array_menu_common);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_tbblue_machine_id,NULL,"Next machine id [%02X]",tbblue_machine_id);
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_add_flags(array_menu_common,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_tbblue_board_id,NULL,"Next board id [%02X]",tbblue_board_id);
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_add_flags(array_menu_common,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO | MENU_ITEM_FLAG_SE_CERRARA);

        //menu_hardware_tbblue_core_version
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_tbblue_core_version,NULL,"Next core version [%d.%d.%d]",
                                tbblue_core_current_version_major,tbblue_core_current_version_minor,tbblue_core_current_version_subminor);
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_add_flags(array_menu_common,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_ES_AVANZADO | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> Spectrum Next","Menú Principal-> Opciones-> Hardware-> Spectrum Next","Menú Principal-> Opcions-> Hardware-> Spectrum Next");

        retorno_menu=menu_dibuja_menu(&hardware_settings_spectrum_next_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Spectrum Next Settings","Opciones Spectrum Next","Opciones Spectrum Next" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_hardware_settings_anticopy_devices(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {



        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,menu_hardware_dinamic_sd1,NULL,"[%c] Dinamic SD1",(dinamic_sd1.v ? 'X' : ' '));


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> Anticopy Devices","Menú Principal-> Opciones-> Hardware-> Dispositivos anticopia","Menú Principal-> Opcions-> Hardware-> Dispositius anticopia");

        retorno_menu=menu_dibuja_menu(&hardware_settings_dma_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Anticopy Devices Settings","Opciones Dispositivos anticopia","Opciones Dispositius anticopia" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_hardware_settings_dma(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {



        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,menu_hardware_datagear_dma,NULL,"[%c] Datagear DMA",(datagear_dma_emulation.v==1 ? 'X' : ' '));
        menu_add_item_menu_es_avanzado(array_menu_common);


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> DMA","Menú Principal-> Opciones-> Hardware-> DMA","Menú Principal-> Opcions-> Hardware-> DMA");

        retorno_menu=menu_dibuja_menu(&hardware_settings_dma_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "DMA Settings","Opciones DMA","Opciones DMA" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_hardware_qimi_mouse(MENU_ITEM_PARAMETERS)
{
    ql_qimi_mouse_enabled ^=1;
}

void menu_hardware_qimi_mouse_sensibilidad(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_default_dynamic("Sensitivity",&ql_qimi_mouse_sensibilidad,3,+1,1,QL_QIMI_MOUSE_MAX_SENSIBILITY,0,1);

}


void menu_hardware_settings_mouse(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_UNASSIGNED,NULL,NULL,"");

        if (MACHINE_IS_SPECTRUM) {

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_kempston_mouse,NULL,"[%c] Kempston Mou~~se",(kempston_mouse_emulation.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_common,'s');

            if (kempston_mouse_emulation.v) {
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_kempston_mouse_sensibilidad,NULL,
                    "Mouse Sensitivity");
                menu_add_item_menu_sufijo_format(array_menu_common," [%2d]",kempston_mouse_factor_sensibilidad);
                menu_add_item_menu_prefijo_format(array_menu_common,"    ");
                menu_add_item_menu_es_avanzado(array_menu_common);
            }
        }

        if (MACHINE_IS_QL) {

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_qimi_mouse,NULL,"[%c] QIMI Mou~~se",(ql_qimi_mouse_enabled ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_common,'s');

            if (ql_qimi_mouse_enabled) {
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_qimi_mouse_sensibilidad,NULL,
                    "Mouse Sensitivity");
                menu_add_item_menu_sufijo_format(array_menu_common," [%2d]",ql_qimi_mouse_sensibilidad);
                menu_add_item_menu_prefijo_format(array_menu_common,"    ");
                menu_add_item_menu_es_avanzado(array_menu_common);
            }

        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> Mouse","Menú Principal-> Opciones-> Hardware-> Mouse","Menú Principal-> Opcions-> Hardware-> Mouse");

        retorno_menu=menu_dibuja_menu(&hardware_settings_mouse_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Mouse Settings","Opciones Mouse","Opcions Mouse" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_hardware_settings_optical_input(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        //menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
            "Enabled","Activado","Activat");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",
            (lightgun_emulation_enabled.v ? 'X' : ' '));
        menu_add_item_menu_opcion_conmuta(array_menu_common,&lightgun_emulation_enabled);
        menu_add_item_menu_es_avanzado(array_menu_common);

        if (lightgun_emulation_enabled.v) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun,NULL,
                "    Type [%s]",lightgun_types_list[lightgun_emulation_type]);
            menu_add_item_menu_tooltip(array_menu_common,"Decide which kind of Optical Input is emulated with the mouse");
            menu_add_item_menu_ayuda(array_menu_common,"Decide which kind of Optical Input is emulated with the mouse");
            menu_add_item_menu_se_cerrara(array_menu_common);
            menu_add_item_menu_genera_ventana(array_menu_common);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_scope,NULL,
                "Show scope","Mostrar mirilla","Mostrar mira");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c]  ",(lightgun_scope.v ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_common);

            //En principio esto solo para unos pocos juegos
            if (lightgun_emulation_type==MAGNUM_AUX || lightgun_emulation_type==MAGNUM_EAR) {
                //lightgun_vertical_threshold
                menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_vertical_threshold,NULL,
                    "Scanline threshold","Rango de scanline","Rang de scanline");
                menu_add_item_menu_prefijo_format(array_menu_common,"[%d]  ",lightgun_vertical_threshold);
                menu_add_item_menu_es_avanzado(array_menu_common);
            }
        }

        /*
        if (menu_hardware_lightgun_aychip_cond()) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_range_x,NULL," X Range: %d",lightgun_range_x);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_range_y,NULL," Y Range: %d",lightgun_range_y);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_y_offset,NULL," Y Offset: %s%d",(lightgun_y_offset ? "-" : "" ), lightgun_y_offset);
            menu_add_item_menu_es_avanzado(array_menu_common);

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_lightgun_solo_brillo,NULL," Detect only white bright: %s",(lightgun_solo_brillo ? "On" : "Off"));
            menu_add_item_menu_es_avanzado(array_menu_common);
        }
        */





        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> Optical Input","Menú Principal-> Opciones-> Hardware-> Entrada óptica","Menú Principal-> Opcions-> Hardware-> Entrada óptica");

        retorno_menu=menu_dibuja_menu(&hardware_settings_optical_input_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Optical Input Settings","Opciones Entrada óptica","Opciones Entrada óptica" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}


void menu_settings_50_60hz(MENU_ITEM_PARAMETERS)
{
    int frecuencia_cambiar=(machine_60hz.v ? 50 : 60);

    char buffer_pregunta[40];
    sprintf(buffer_pregunta,"Change to %d Hz?",frecuencia_cambiar);

    if (menu_confirm_yesno(buffer_pregunta)) {
        switch_machine_frequency_refresh_video();
    }
}

void menu_settings_hardware_baseconf_modes_register_video(MENU_ITEM_PARAMETERS)
{
    baseconf_avr_modes_register ^=0x01;
}

void menu_settings_hardware_baseconf_modes_register_audio(MENU_ITEM_PARAMETERS)
{
    baseconf_avr_modes_register ^=0x02;
}

// Recorre los raster de BaseConf implementados; sin parámetros ni retorno.
void menu_settings_hardware_baseconf_modes_register_video_timings(MENU_ITEM_PARAMETERS)
{
    int modo=(baseconf_avr_modes_register>>4) & 3;
    modo=(modo==0) ? 2 : (modo==2 ? 3 : 0);
    baseconf_avr_modes_register=(baseconf_avr_modes_register&~0x30)|(modo<<4);

    //printf("baseconf_avr_modes_register: %02XH\n",baseconf_avr_modes_register);
}

void menu_settings_hardware_baseconf(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        /*
           Bit 0: salida de vídeo, 0=TV, 1=VGA.
            Bit 1: salida de audio, 0=beeper/Covox, 1=tape out.
            Bits 2 y 3: reservados.
            Bits 4 y 5: tiempos de pantalla, 00=Pentagon, 01=60 Hz,
            10=Spectrum 48K, 11=Spectrum 128K.
            Bits 6 y 7: reservados. El valor inicial 31H indica 128K VGA.
                z80_byte baseconf_avr_modes_register=0x31;
        */

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Modes Register --- ");

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_hardware_baseconf_modes_register_video,NULL,
            "Video output:  [%s]",(baseconf_avr_modes_register & 0x01 ? "VGA" : "TV"));
        menu_add_item_menu_tooltip(array_menu_common,"Changing this register does not alter anything on emulation, is just informative for the ZX Evo Reset Service menu");
        menu_add_item_menu_ayuda(array_menu_common,"Changing this register does not alter anything on emulation, is just informative for the ZX Evo Reset Service menu");


        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_hardware_baseconf_modes_register_audio,NULL,
            "Audio output:  [%s]",(baseconf_avr_modes_register & 0x02 ? "Tape Out" : "Beeper/Covox"));
        menu_add_item_menu_tooltip(array_menu_common,"Changing this register does not alter anything on emulation, is just informative for the ZX Evo Reset Service menu");
        menu_add_item_menu_ayuda(array_menu_common,"Changing this register does not alter anything on emulation, is just informative for the ZX Evo Reset Service menu");

        char *video_timings[]={"Pentagon","60 Hz (unsupported)","Spectrum 48K","Spectrum 128K"};

        int modo=(baseconf_avr_modes_register>>4) & 3;
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_hardware_baseconf_modes_register_video_timings,NULL,
            "Video timings: [%s]",video_timings[modo]);
        menu_add_item_menu_tooltip(array_menu_common,"Select Pentagon, Spectrum 48K or Spectrum 128K raster timing");
        menu_add_item_menu_ayuda(array_menu_common,"Select Pentagon, Spectrum 48K or Spectrum 128K raster timing. The AVR 60 Hz mode is not emulated");


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Hardware-> Baseconf","Menú Principal-> Opciones-> Hardware-> Baseconf","Menú Principal-> Opcions-> Hardware-> Baseconf");

        retorno_menu=menu_dibuja_menu(&settings_hardware_baseconf_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Baseconf Settings","Opciones Baseconf","Opcions Baseconf" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Si este menu lo definimos como un menu tabulado,
                //si hay alguna accion disparada en la que se haya pulsado ESC,
                //no queremos que cierre este menu
                //salir_todos_menus=0;

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


//menu hardware settings
void menu_hardware_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial(&array_menu_hardware_settings,"",MENU_OPCION_UNASSIGNED,NULL,NULL);




        if (MACHINE_IS_Z88) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_set_z88_clock,NULL,
                "Sync Z88 clock","Sincronizar reloj Z88","Sincronitzar rellotge Z88");
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Sync Z88 clock to the current time");
            menu_add_item_menu_ayuda(array_menu_hardware_settings,"Sync Z88 clock to the current time");
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
            menu_add_item_menu_se_cerrara(array_menu_hardware_settings);
            menu_add_item_menu_separator(array_menu_hardware_settings);
        }


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_anticopy_devices,NULL,
                "Anticopy Devices","Dispositivos anticopia","Dispositius anticopia");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }


        menu_add_item_menu_format(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_audio,NULL,"~~Audio");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'a');
        menu_add_item_menu_tooltip(array_menu_hardware_settings,"Audio settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Audio settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);

        if (MACHINE_IS_BASECONF) {
            menu_add_item_menu_format(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_hardware_baseconf,NULL,"Baseconf");
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Baseconf settings");
            menu_add_item_menu_ayuda(array_menu_hardware_settings,"Baseconf settings");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        }



        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_cpu_settings,NULL,
            "~~CPU","~~CPU","~~CPU");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'c');
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Change some CPU settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Change some CPU settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        menu_add_item_menu_es_avanzado(array_menu_hardware_settings);


        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_dma,NULL,
                "~~DMA","~~DMA","~~DMA");
            menu_add_item_menu_shortcut(array_menu_hardware_settings,'d');
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }


        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_joystick_settings,NULL,
            "~~Joystick","~~Joystick","~~Joystick");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'j');
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Change Joystick settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Change Joystick settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);




        //Keyboard settings
        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_keyboard_settings,NULL,
            "~~Keyboard","te~~klado","te~~klat");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'k');
        menu_add_item_menu_tooltip(array_menu_hardware_settings,"Hardware settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Hardware settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);



        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_memory_settings,NULL,
            "~~Memory","~~Memoria","~~Memoria");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'m');
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        menu_add_item_menu_es_avanzado(array_menu_hardware_settings);



        if (MACHINE_IS_SPECTRUM || MACHINE_IS_QL) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_mouse,NULL,
                "Mou~~se","Mou~~se","Mou~~se");
            menu_add_item_menu_shortcut(array_menu_hardware_settings,'s');
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_optical_input,NULL,
                "~~Optical Input","Entrada ~~óptica","Entrada ~~optica");
            menu_add_item_menu_shortcut(array_menu_hardware_settings,'o');
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }


        if (MACHINE_IS_SPECTRUM || MACHINE_IS_ZX81_TYPE) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_printers,NULL,
                "~~Printer","Im~~presora","Im~~pressora");
            menu_add_item_menu_shortcut(array_menu_hardware_settings,'p');
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        }

        //Aqui permito que el menu aparezca en cualquier maquina, aunque en algunas no este implementado (por ejemplo QL)


        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_realjoystick,menu_hardware_realjoystick_cond,
            "~~Real joystick","Joystick ~~real","Joystick ~~real");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'r');
        menu_add_item_menu_tooltip(array_menu_hardware_settings,"Settings for the real joystick");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Settings for the real joystick");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);

        if (MACHINE_IS_QL) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_rtc_settings,NULL,
                "RTC","RTC","RTC");

            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Settings for the real time clock");
            menu_add_item_menu_ayuda(array_menu_hardware_settings,"Settings for the real time clock");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
        }

        if (MACHINE_IS_TBBLUE) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_hardware_settings_spectrum_next,NULL,
                "Spectrum Next","Spectrum Next","Spectrum Next");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }

        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_storage,NULL,
            "S~~torage","Almacenamien~~to","Emmagatzema~~tge");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'t');
        menu_add_item_menu_tooltip(array_menu_hardware_settings,"Storage settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Storage settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);

        if (menu_cond_realvideo() &&
            (MACHINE_IS_SPECTRUM || MACHINE_IS_ZX8081)
        ) {

            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_tv,NULL,
                "TV","TV","TV");
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"TV settings");
            menu_add_item_menu_ayuda(array_menu_hardware_settings,"TV settings");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_ula_settings,NULL,
                "~~ULA","~~ULA","~~ULA");
            menu_add_item_menu_shortcut(array_menu_hardware_settings,'u');
            menu_add_item_menu_tooltip(array_menu_hardware_settings,"Change some ULA settings");
            menu_add_item_menu_ayuda(array_menu_hardware_settings,"Change some ULA settings");
            menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);
            menu_add_item_menu_es_avanzado(array_menu_hardware_settings);
        }


        //menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_display,NULL,
        //    "Emulated ~~Display","~~Display emulado","~~Display emulat");
        menu_add_item_menu_en_es_ca(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_display,NULL,
            "~~Video","~~Video","~~Video");
        menu_add_item_menu_shortcut(array_menu_hardware_settings,'v');
        menu_add_item_menu_tooltip(array_menu_hardware_settings,"Video settings");
        menu_add_item_menu_ayuda(array_menu_hardware_settings,"Video settings");
        menu_add_item_menu_tiene_submenu(array_menu_hardware_settings);





        if (MACHINE_IS_SMS || MACHINE_IS_SG1000 || MACHINE_IS_MSX || MACHINE_IS_COLECO || MACHINE_IS_TIMEX_TS2068 ||
            MACHINE_IS_SVI || MACHINE_IS_MICRODIGITAL_TK90X_TK95_ULA_MICRODIGITAL) {
            menu_add_item_menu_separator(array_menu_hardware_settings);
            menu_add_item_menu_format(array_menu_hardware_settings,MENU_OPCION_NORMAL,menu_settings_50_60hz,NULL,
                "Machine refresh rate [%d Hz]",get_frequency_refresh_video() );
            menu_add_item_menu_genera_ventana(array_menu_hardware_settings);
            menu_add_item_menu_se_cerrara(array_menu_hardware_settings);
        }

        menu_add_item_menu_separator(array_menu_hardware_settings);



        menu_add_ESC_item(array_menu_hardware_settings);

        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_hardware_settings,
            "Main Menu-> Settings-> Hardware","Menú Principal-> Opciones-> Hardware","Menú Principal-> Opcions-> Hardware");

        retorno_menu=menu_dibuja_menu(&hardware_settings_opcion_seleccionada,&item_seleccionado,array_menu_hardware_settings,
            "Hardware Settings","Opciones Hardware","Opcions Hardware" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);


}

void menu_storage_settings_fast_autoload(MENU_ITEM_PARAMETERS)
{
    fast_autoload.v ^=1;
}


void menu_tape_autoloadtape(MENU_ITEM_PARAMETERS)
{
        noautoload.v ^=1;
}

void menu_tape_autoselectfileopt(MENU_ITEM_PARAMETERS)
{
        autoselect_snaptape_options.v ^=1;
}


//menu storage settings
void menu_settings_storage(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_settings_storage;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_settings_storage,MENU_OPCION_NORMAL,menu_tape_autoloadtape,NULL,
            "~~Autoload medium","~~Autocargar medio","~~Autocarregar medi");
        menu_add_item_menu_prefijo_format(array_menu_settings_storage,"[%c] ", (noautoload.v==0 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_storage,'a');
        menu_add_item_menu_tooltip(array_menu_settings_storage,"Autoload medium and set machine");
        menu_add_item_menu_ayuda(array_menu_settings_storage,"This option first change to the machine that handles the medium file type selected (tape, cartridge, etc), resets it, set some default machine values, and then, it sends "
            "a LOAD sentence to load the medium\n"
            "Note: The machine is changed only using smartload. Inserting a medium only resets the machine but does not change it");


        if (noautoload.v==0) {
            menu_add_item_menu_en_es_ca(array_menu_settings_storage,MENU_OPCION_NORMAL,menu_storage_settings_fast_autoload,NULL,
                "Fast autoloa~~d","Autocargar rápi~~do","Autocarregar ràpi~~d");
            menu_add_item_menu_prefijo_format(array_menu_settings_storage,"[%c] ",(fast_autoload.v ? 'X' : ' ' ) );
            menu_add_item_menu_shortcut(array_menu_settings_storage,'d');
            menu_add_item_menu_tooltip(array_menu_settings_storage,"Do the autoload process at top speed");
            menu_add_item_menu_ayuda(array_menu_settings_storage,"Do the autoload process at top speed");
        }


        menu_add_item_menu_en_es_ca(array_menu_settings_storage,MENU_OPCION_NORMAL,menu_tape_autoselectfileopt,NULL,
            "A~~utoselect medium opts","A~~utoseleccionar opcs. medio","A~~utoseleccionar opcs. medi");
        menu_add_item_menu_prefijo_format(array_menu_settings_storage,"[%c] ", (autoselect_snaptape_options.v==1 ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_settings_storage,'u');
        menu_add_item_menu_tooltip(array_menu_settings_storage,"Detect options for the selected medium file and the needed machine");
        menu_add_item_menu_ayuda(array_menu_settings_storage,"The emulator uses a database for different included programs "
            "(and some other not included) and reads .config files to select emulator settings and the needed machine "
            "to run them. If you disable this, the database nor the .config files are read");


        menu_add_item_menu_en_es_ca(array_menu_settings_storage,MENU_OPCION_NORMAL,NULL,NULL,
            "Accelerate ~~load","Acelerar ~~load","Accelerar ~~load");
        menu_add_item_menu_prefijo_format(array_menu_settings_storage,"[%c] ",(storage_accelerate_loading.v ? 'X' : ' ' ) );
        menu_add_item_menu_opcion_conmuta(array_menu_settings_storage,&storage_accelerate_loading);
        menu_add_item_menu_shortcut(array_menu_settings_storage,'l');
        menu_add_item_menu_tooltip(array_menu_settings_storage,"Accelerate loading");
        menu_add_item_menu_ayuda(array_menu_settings_storage,"Accelerate loading");


        menu_add_item_menu_en_es_ca(array_menu_settings_storage,MENU_OPCION_NORMAL,NULL,NULL,
            "Accelerate ~~save","Acelerar ~~save","Accelerar ~~save");
        menu_add_item_menu_prefijo_format(array_menu_settings_storage,"[%c] ",(storage_accelerate_saving.v ? 'X' : ' ' ) );
        menu_add_item_menu_opcion_conmuta(array_menu_settings_storage,&storage_accelerate_saving);
        menu_add_item_menu_shortcut(array_menu_settings_storage,'s');
        menu_add_item_menu_tooltip(array_menu_settings_storage,"Accelerate saving");
        menu_add_item_menu_ayuda(array_menu_settings_storage,"Accelerate saving");


        if (!MACHINE_IS_Z88 && !MACHINE_IS_CHLOE && !MACHINE_IS_QL) {
            menu_add_item_menu_separator(array_menu_settings_storage);

            menu_add_item_menu_en_es_ca(array_menu_settings_storage,MENU_OPCION_NORMAL,menu_settings_tape,NULL,
                "~~Tape","Cin~~ta","Cin~~ta");
            menu_add_item_menu_shortcut(array_menu_settings_storage,'t');
            menu_add_item_menu_tiene_submenu(array_menu_settings_storage);
        }




        menu_add_item_menu_separator(array_menu_settings_storage);

        menu_add_ESC_item(array_menu_settings_storage);

        menu_add_item_menu_index_full_path(array_menu_settings_storage,
            "Main Menu-> Settings-> Hardware-> Storage","Menú Principal-> Opciones-> Hardware-> Almacenamiento","Menú Principal-> Opcions-> Hardware-> Emmagatzematge");


        retorno_menu=menu_dibuja_menu(&settings_storage_opcion_seleccionada,&item_seleccionado,array_menu_settings_storage,
            "Storage Settings","Opciones Almacenamiento","Opcions Emmagatzematge" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}



void menu_display_snow_effect(MENU_ITEM_PARAMETERS)
{
    snow_effect_enabled.v ^=1;
}


void menu_display_inves_ula_bright_error(MENU_ITEM_PARAMETERS)
{
    inves_ula_bright_error.v ^=1;
}









void menu_display_gigascreen(MENU_ITEM_PARAMETERS)
{
        if (gigascreen_enabled.v) disable_gigascreen();
        else enable_gigascreen();
}

void menu_display_chroma81(MENU_ITEM_PARAMETERS)
{
        if (chroma81.v) disable_chroma81();
        else enable_chroma81();
}

void menu_display_ulaplus(MENU_ITEM_PARAMETERS)
{
        if (ulaplus_presente.v) disable_ulaplus();
        else enable_ulaplus();
}


void menu_display_autodetect_chroma81(MENU_ITEM_PARAMETERS)
{
    autodetect_chroma81.v ^=1;
}


void menu_display_spectra(MENU_ITEM_PARAMETERS)
{
    if (spectra_enabled.v) spectra_disable();
    else spectra_enable();
}

void menu_display_snow_effect_margin(MENU_ITEM_PARAMETERS)
{
    snow_effect_min_value++;
    if (snow_effect_min_value==8) snow_effect_min_value=1;
}

void menu_display_timex_video(MENU_ITEM_PARAMETERS)
{
    if (timex_video_emulation.v) disable_timex_video();
    else enable_timex_video();
}



void menu_display_timex_video_512192(MENU_ITEM_PARAMETERS)
{

    timex_mode_512192_real.v ^=1;
}

void menu_display_cpc_force_mode(MENU_ITEM_PARAMETERS)
{
    if (cpc_forzar_modo_video.v==0) {
        cpc_forzar_modo_video.v=1;
        cpc_forzar_modo_video_modo=0;
    }
    else {
        cpc_forzar_modo_video_modo++;
        if (cpc_forzar_modo_video_modo==4) {
            cpc_forzar_modo_video_modo=0;
            cpc_forzar_modo_video.v=0;
        }
    }
}

void menu_display_refresca_sin_colores(MENU_ITEM_PARAMETERS)
{
    scr_refresca_sin_colores.v ^=1;
    modificado_border.v=1;
}


void menu_display_timex_force_line_512192(MENU_ITEM_PARAMETERS)
{
    if (timex_ugly_hack_last_hires==0) timex_ugly_hack_last_hires=198;

            char string_num[4];

        sprintf (string_num,"%d",timex_ugly_hack_last_hires);

        menu_ventana_scanf("Scanline",string_num,4);

        timex_ugly_hack_last_hires=parse_string_to_number(string_num);
}

void menu_display_timex_ugly_hack(MENU_ITEM_PARAMETERS)
{
    timex_ugly_hack_enabled ^=1;
}

void menu_spritechip(MENU_ITEM_PARAMETERS)
{
    if (spritechip_enabled.v) spritechip_disable();
    else spritechip_enable();
}


void menu_display_emulate_fast_zx8081(MENU_ITEM_PARAMETERS)
{
    video_fast_mode_emulation.v ^=1;
    modificado_border.v=1;
}



void menu_display_emulate_zx8081display_spec(MENU_ITEM_PARAMETERS)
{
    if (simulate_screen_zx8081.v==1) simulate_screen_zx8081.v=0;
    else {
        simulate_screen_zx8081.v=1;
        umbral_simulate_screen_zx8081=4;
    }
    modificado_border.v=1;
}


void menu_display_osd_word_kb_length(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Length? (10-100)",&adventure_keyboard_key_length,4,+10,10,100,0);


}


void menu_display_osd_word_kb_finalspc(MENU_ITEM_PARAMETERS)
{
    adventure_keyboard_send_final_spc ^=1;
}


void menu_display_emulate_zx8081_thres(MENU_ITEM_PARAMETERS)
{

/*
        char string_thres[3];

        sprintf (string_thres,"%d",umbral_simulate_screen_zx8081);

        menu_ventana_scanf("Pixel Threshold",string_thres,3);

    umbral_simulate_screen_zx8081=parse_string_to_number(string_thres);
    if (umbral_simulate_screen_zx8081<1 || umbral_simulate_screen_zx8081>16) umbral_simulate_screen_zx8081=4;
*/

    menu_ventana_scanf_numero_enhanced("Pixel Threshold",&umbral_simulate_screen_zx8081,3,+1,1,16,0);


}


int menu_display_settings_disp_zx8081_spectrum(void)
{

    //esto solo en spectrum y si el driver no es curses y si no hay rainbow
    if (!strcmp(scr_new_driver_name,"curses")) return 0;
    if (rainbow_enabled.v==1) return 0;

    return !menu_cond_zx8081();
}


void menu_display_arttext(MENU_ITEM_PARAMETERS)
{
    texto_artistico.v ^=1;
}



#ifdef COMPILE_AA
void menu_display_slowaa(MENU_ITEM_PARAMETERS)
{
    scraa_fast ^=1;
}
#else
void menu_display_slowaa(MENU_ITEM_PARAMETERS){}
#endif



void menu_display_zx8081_wrx(MENU_ITEM_PARAMETERS)
{
    if (wrx_present.v) {
        disable_wrx();
    }

    else {
        enable_wrx();
    }
    //wrx_present.v ^=1;
}








int menu_display_emulate_zx8081_cond(void)
{
    return simulate_screen_zx8081.v;
}


void menu_display_autodetect_rainbow(MENU_ITEM_PARAMETERS)
{
    autodetect_rainbow.v ^=1;
}

void menu_display_autodetect_wrx(MENU_ITEM_PARAMETERS)
{
        autodetect_wrx.v ^=1;
}

int menu_display_aa_cond(void)
{
        if (!strcmp(scr_new_driver_name,"aa")) return 1;

        else return 0;
}


void menu_display_tsconf_vdac(MENU_ITEM_PARAMETERS)
{
    tsconf_vdac_with_pwm.v ^=1;

    menu_interface_rgb_inverse_common();
}

void menu_display_tsconf_pal_depth(MENU_ITEM_PARAMETERS)
{
    tsconf_palette_depth--;
    if (tsconf_palette_depth<2) tsconf_palette_depth=5;

    menu_interface_rgb_inverse_common();

}

void menu_display_rainbow(MENU_ITEM_PARAMETERS)
{
    if (rainbow_enabled.v==0) enable_rainbow();
    else disable_rainbow();


}

void menu_vofile_insert(MENU_ITEM_PARAMETERS)
{

        if (vofile_inserted.v==0) {
                init_vofile();
                //Si todo ha ido bien
                if (vofile_inserted.v) {
                        menu_generic_message_format("File information","%s\n%s\n\n%s",
                                                last_message_helper_aofile_vofile_file_format,last_message_helper_aofile_vofile_bytes_minute_video,last_message_helper_aofile_vofile_util);
                }

        }

        else if (vofile_inserted.v==1) {
                close_vofile();
        }

}


int menu_vofile_cond(void)
{
        if (vofilename!=NULL) return 1;
        else return 0;
}

void menu_vofile(MENU_ITEM_PARAMETERS)
{

        vofile_inserted.v=0;


        char *filtros[2];

        filtros[0]="rwv";
        filtros[1]=0;


        if (menu_filesel_save("Select Video File",filtros,vofilename_file)==1) {

                 //Ver si archivo existe y preguntar
                struct stat buf_stat;

                if (stat(vofilename_file, &buf_stat)==0) {

                        if (menu_confirm_yesno_texto("File exists","Overwrite?")==0) {
                                vofilename=NULL;
                                return;
                        }

                }



                vofilename=vofilename_file;
        }

        else {
                vofilename=NULL;
        }


}

void menu_vofile_fps(MENU_ITEM_PARAMETERS)
{
    if (vofile_fps==1) {
        vofile_fps=50;
        return;
    }

        if (vofile_fps==2) {
                vofile_fps=1;
                return;
        }


        if (vofile_fps==5) {
                vofile_fps=2;
                return;
        }

        if (vofile_fps==10) {
                vofile_fps=5;
                return;
        }

        if (vofile_fps==25) {
                vofile_fps=10;
                return;
        }


        if (vofile_fps==50) {
                vofile_fps=25;
                return;
        }

}

int menu_display_curses_cond(void)
{
    if (!strcmp(scr_new_driver_name,"curses")) return 1;

    else return 0;
}


int menu_display_cursesstdout_cond(void)
{
    if (menu_display_curses_cond() ) return 1;
    if (menu_cond_stdout() ) return 1;

    return 0;
}



int menu_display_cursesstdoutsimpletext_cond(void)
{
    if (menu_display_cursesstdout_cond() ) return 1;
    if (menu_cond_simpletext() ) return 1;

    return 0;
}



int menu_display_arttext_cond(void)
{

    if (!menu_display_cursesstdout_cond()) return 0;

    //en zx80 y 81 no hay umbral, no tiene sentido. ahora si. hay rainbow de zx8081
    //if (machine_type>=20 && machine_type<=21) return 0;
    if (use_scrcursesw.v) return 1;
    if (texto_artistico.v) return 1;

    return 0;
}

int menu_cond_stdout_simpletext(void)
{
    if (menu_cond_stdout() || menu_cond_simpletext() ) return 1;
    return 0;
}


//En curses y stdout solo se permite para zx8081
int menu_cond_realvideo_curses_stdout_zx8081(void)
{
    if (menu_cond_stdout() || menu_cond_curses() ) {
        if (MACHINE_IS_SPECTRUM ) return 0;
    }

    return 1;
}


void menu_display_stdout_simpletext_automatic_redraw(MENU_ITEM_PARAMETERS)
{
    stdout_simpletext_automatic_redraw.v ^=1;
}



void menu_display_send_ansi(MENU_ITEM_PARAMETERS)
{
    screen_text_accept_ansi ^=1;
}

void menu_display_arttext_thres(MENU_ITEM_PARAMETERS)
{

        char string_thres[3];

        sprintf (string_thres,"%d",umbral_arttext);

        menu_ventana_scanf("Pixel Threshold",string_thres,3);

        umbral_arttext=parse_string_to_number(string_thres);
        if (umbral_arttext<1 || umbral_arttext>16) umbral_arttext=4;

}


void menu_display_text_brightness(MENU_ITEM_PARAMETERS)
{

        char string_bri[4];

        sprintf (string_bri,"%d",screen_text_brightness);

        menu_ventana_scanf("Brightness? (0-100)",string_bri,4);

    int valor=parse_string_to_number(string_bri);
    if (valor<0 || valor>100) debug_printf (VERBOSE_ERR,"Invalid brightness value %d",valor);

    else screen_text_brightness=valor;

}






void menu_display_stdout_simpletext_fps(MENU_ITEM_PARAMETERS)
{
        char string_fps[3];

        sprintf (string_fps,"%d",50/scrstdout_simpletext_refresh_factor);

        menu_ventana_scanf("FPS? (1-50)",string_fps,3);

        int valor=parse_string_to_number(string_fps);
        scr_set_fps_stdout_simpletext(valor);

}


void menu_display_ocr_23606(MENU_ITEM_PARAMETERS)
{

ocr_settings_not_look_23606.v ^=1;

}

void menu_display_text_all_refresh_pixel(MENU_ITEM_PARAMETERS)
{

screen_text_all_refresh_pixel.v ^=1;

}

void menu_display_text_all_refresh_pixel_invert(MENU_ITEM_PARAMETERS)
{

screen_text_all_refresh_pixel_invert.v ^=1;

}


void menu_display_text_all_refresh_pixel_scale(MENU_ITEM_PARAMETERS)
{
// screen_text_all_refresh_pixel_scale
char string_bri[3];

        sprintf (string_bri,"%d",screen_text_all_refresh_pixel_scale);

        menu_ventana_scanf("Scale? (1-99)",string_bri,3);

    int valor=parse_string_to_number(string_bri);
    if (valor<1 || valor>99) debug_printf (VERBOSE_ERR,"Invalid scale value %d",valor);

    else screen_text_all_refresh_pixel_scale=valor;

}

void menu_display_text_all_refresh_pixel_max_ancho(MENU_ITEM_PARAMETERS)
{
    char string_bri[5];

    sprintf (string_bri,"%d",scr_refresca_pantalla_tsconf_text_max_ancho);

    menu_ventana_scanf("Max width? (1-9999)",string_bri,5);

    int valor=parse_string_to_number(string_bri);
    if (valor<1 || valor>9999) debug_printf (VERBOSE_ERR,"Invalid max width value %d",valor);

    else scr_refresca_pantalla_tsconf_text_max_ancho=valor;
}

void menu_display_text_all_refresh_pixel_offset_x(MENU_ITEM_PARAMETERS)
{
    char string_bri[5];

    sprintf (string_bri,"%d",scr_refresca_pantalla_tsconf_text_offset_x);

    menu_ventana_scanf("X-Offset? (0-9999)",string_bri,5);

    int valor=parse_string_to_number(string_bri);
    if (valor<0 || valor>9999) debug_printf (VERBOSE_ERR,"Invalid X-Offset value %d",valor);

    else scr_refresca_pantalla_tsconf_text_offset_x=valor;
}


void menu_display_text_all_refresh_pixel_max_alto(MENU_ITEM_PARAMETERS)
{
    char string_bri[5];

    sprintf (string_bri,"%d",scr_refresca_pantalla_tsconf_text_max_alto);

    menu_ventana_scanf("Max height? (1-9999)",string_bri,5);

    int valor=parse_string_to_number(string_bri);
    if (valor<1 || valor>9999) debug_printf (VERBOSE_ERR,"Invalid max height value %d",valor);

    else scr_refresca_pantalla_tsconf_text_max_alto=valor;
}

void menu_display_text_all_refresh_pixel_offset_y(MENU_ITEM_PARAMETERS)
{
    char string_bri[5];

    sprintf (string_bri,"%d",scr_refresca_pantalla_tsconf_text_offset_y);

    menu_ventana_scanf("Y-Offset? (0-9999)",string_bri,5);

    int valor=parse_string_to_number(string_bri);
    if (valor<0 || valor>9999) debug_printf (VERBOSE_ERR,"Invalid Y-Offset value %d",valor);

    else scr_refresca_pantalla_tsconf_text_offset_y=valor;
}


#ifdef COMPILE_CURSESW
void menu_display_cursesw_ext(MENU_ITEM_PARAMETERS)
{
    use_scrcursesw.v ^=1;

    if (use_scrcursesw.v) {
        //Reiniciar locale
        cursesw_ext_init();
    }
}
#endif


void menu_textdrivers_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_textdrivers_settings;
        menu_item item_seleccionado;
        int retorno_menu;
        do {

        char buffer_string[50];


        //Como no sabemos cual sera el item inicial, metemos este sin asignar, que se sobreescribe en el siguiente menu_add_item_menu
        //menu_add_item_menu_inicial(&array_menu_textdrivers_settings,"---Text Driver Settings--",MENU_OPCION_UNASSIGNED,NULL,NULL);
        menu_add_item_menu_inicial(&array_menu_textdrivers_settings,"",MENU_OPCION_UNASSIGNED,NULL,NULL);


                //para stdout y simpletext
                if (menu_cond_stdout_simpletext() ) {
                        menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_stdout_simpletext_automatic_redraw,NULL,"[%c]   Stdout automatic redraw", (stdout_simpletext_automatic_redraw.v==1 ? 'X' : ' ') );
                        menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"It enables automatic display redraw");
                        menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"It enables automatic display redraw");


                        menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_send_ansi,NULL,"[%c]   Send ANSI Ctrl Sequence",(screen_text_accept_ansi==1 ? 'X' : ' ') );

                        if (stdout_simpletext_automatic_redraw.v) {
                            menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_stdout_simpletext_fps,NULL,"[%2d]  Redraw fps", 50/scrstdout_simpletext_refresh_factor);
                        }

                }

        if (menu_display_cursesstdout_cond() ) {
                        //solo en caso de curses o stdout


                        menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_arttext,menu_display_cursesstdout_cond,"[%c]   Text artistic emulation", (texto_artistico.v==1 ? 'X' : ' ') );
                        menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"Write different artistic characters for unknown 4x4 rectangles, "
                                        "on stdout and curses drivers");

                        menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"Write different artistic characters for unknown 4x4 rectangles, "
                                        "on curses, stdout and simpletext drivers. "
                                        "If disabled, unknown characters are written with ?");

#ifdef COMPILE_CURSESW
                        menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_cursesw_ext,NULL,"[%c]   Extended utf blocky", (use_scrcursesw.v ? 'X' : ' ') );
                        menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"Use extended utf characters to have 64x48 display, only for curses driver and machines: Spectrum (realvideo enabled or not) and ZX80/81 (only for realvideo enabled)");
                        menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"Use extended utf characters to have 64x48 display, only for curses driver and machines: Spectrum (realvideo enabled or not) and ZX80/81 (only for realvideo enabled)");
#endif



                        menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_arttext_thres,menu_display_arttext_cond,"[%2d]  Pixel threshold",umbral_arttext);
                        menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"Pixel Threshold to decide which artistic character write in a 4x4 rectangle, "
                                        "on curses, stdout and simpletext drivers with text artistic emulation or utf enabled");
                        menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"Pixel Threshold to decide which artistic character write in a 4x4 rectangle, "
                                        "on curses, stdout and simpletext drivers with text artistic emulation or utf enabled");







                        if (rainbow_enabled.v) {
                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_brightness,NULL,"[%3d] Text brightness",screen_text_brightness);
                                menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"Text brightness used on some machines and text drivers, like tsconf");
                                menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"Text brightness used on some machines and text drivers, like tsconf");

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel,NULL,"[%c] All pixel to text",(screen_text_all_refresh_pixel.v ? 'X' : ' ' ));

                                if (screen_text_all_refresh_pixel.v) {

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_scale,NULL,"[1:%d] Scale",screen_text_all_refresh_pixel_scale );

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_invert,NULL,"[%c] Invert text",(screen_text_all_refresh_pixel_invert.v ? 'X' : ' ' ));

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_max_ancho,NULL,"[%d] Max width (in chars)",scr_refresca_pantalla_tsconf_text_max_ancho);

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_offset_x,NULL,"[%d] X-Offset (in chars)",scr_refresca_pantalla_tsconf_text_offset_x);

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_max_alto,NULL,"[%d] Max height (in chars)",scr_refresca_pantalla_tsconf_text_max_alto);

                                menu_add_item_menu_format(array_menu_textdrivers_settings,MENU_OPCION_NORMAL,menu_display_text_all_refresh_pixel_offset_y,NULL,"[%d] Y-Offset (in chars)",scr_refresca_pantalla_tsconf_text_offset_y);


                                }








                        }





                }






if (menu_display_aa_cond() ) {

#ifdef COMPILE_AA
                        sprintf (buffer_string,"Slow AAlib emulation: %s", (scraa_fast==0 ? "On" : "Off"));
#else
                        sprintf (buffer_string,"Slow AAlib emulation: Off");
#endif
                        menu_add_item_menu(array_menu_textdrivers_settings,buffer_string,MENU_OPCION_NORMAL,menu_display_slowaa,menu_display_aa_cond);

                        menu_add_item_menu_tooltip(array_menu_textdrivers_settings,"Enable slow aalib emulation; slow is a little better");
                        menu_add_item_menu_ayuda(array_menu_textdrivers_settings,"Enable slow aalib emulation; slow is a little better");

                }



                menu_add_item_menu_separator(array_menu_textdrivers_settings);
                //menu_add_item_menu(array_menu_textdrivers_settings,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_textdrivers_settings);

                retorno_menu=menu_dibuja_menu_no_title_lang(&textdrivers_settings_opcion_seleccionada,&item_seleccionado,array_menu_textdrivers_settings,"Text Driver Settings" );



                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}



//void menu_display_cpc_double_vsync(MENU_ITEM_PARAMETERS)
//{
//	cpc_send_double_vsync.v ^=1;
//}



void menu_display_16c_mode(MENU_ITEM_PARAMETERS)
{
    if (pentagon_16c_mode_available.v) disable_16c_mode();
    else enable_16c_mode();
}

void menu_display_tbblue_store_scanlines(MENU_ITEM_PARAMETERS)
{
    tbblue_store_scanlines.v ^=1;
}

void menu_display_tbblue_store_scanlines_border(MENU_ITEM_PARAMETERS)
{
    tbblue_store_scanlines_border.v ^=1;
}

void menu_display_vdp_9918a_unlimited_sprites_line(MENU_ITEM_PARAMETERS)
{
    vdp_9918a_unlimited_sprites_line.v ^=1;
}

void menu_display_sms_disable_raster_interrupt(MENU_ITEM_PARAMETERS)
{
    sms_disable_raster_interrupt.v ^=1;
}

void menu_display_sms_only_one_raster_int_frame(MENU_ITEM_PARAMETERS)
{
    sms_only_one_raster_int_frame.v ^=1;
}

void menu_display_msx_loading_stripes(MENU_ITEM_PARAMETERS)
{
    msx_loading_stripes.v ^=1;
}

/*
void menu_display_ql_simular_parpadeo(MENU_ITEM_PARAMETERS)
{
    ql_simular_parpadeo_cursor.v ^=1;
}
*/

void menu_display_tbblue_optimized_sprite_render(MENU_ITEM_PARAMETERS)
{
    tbblue_disable_optimized_sprites.v ^=1;
}

//void menu_display_cpc_end_frame_workaround(MENU_ITEM_PARAMETERS)
//{
//    cpc_endframe_workaround.v ^=1;
//}

void menu_display_sms_wonderboy_scroll_hack(MENU_ITEM_PARAMETERS)
{
    sms_wonderboy_scroll_hack.v ^=1;
}

void menu_interface_rgb_inverse_common(void)
{
    modificado_border.v=1;
    screen_init_colour_table();

        //Dado que se han cambiado la paleta de colores, hay que vaciar la putpixel cache
        clear_putpixel_cache();

    menu_init_footer();
}


void menu_settings_display_z88_shortcuts(MENU_ITEM_PARAMETERS)
{
    z88_hide_keys_shortcuts.v ^=1;

    screen_z88_draw_lower_screen();
}

void menu_display_pcw_black_white(MENU_ITEM_PARAMETERS)
{
    pcw_black_white_display.v ^=1;
}

void menu_display_pcw_always_on(MENU_ITEM_PARAMETERS)
{
    pcw_always_on_display.v ^=1;
}

void menu_display_pcw_do_not_inverse(MENU_ITEM_PARAMETERS)
{
    pcw_do_not_inverse_display.v ^=1;
}

void menu_display_pcw_do_not_scroll(MENU_ITEM_PARAMETERS)
{
    pcw_do_not_scroll.v ^=1;
}

void menu_display_pcw_video_mode(MENU_ITEM_PARAMETERS)
{
    pcw_video_mode++;
    if (pcw_video_mode==4) pcw_video_mode=0;

    pcw_init_colour_palette_mode(pcw_video_mode);
}

void menu_display_pcw_mode1_palette(MENU_ITEM_PARAMETERS)
{
    pcw_mode1_palette++;
    if (pcw_mode1_palette==4) pcw_mode1_palette=0;
}

void menu_display_force_zx81_chr_128(MENU_ITEM_PARAMETERS)
{
    force_zx81_chr_128.v ^=1;
}



void menu_display_flash_color(MENU_ITEM_PARAMETERS)
{
    spectrum_flash_color_mode.v ^=1;
}

void menu_display_pcw_allow_videomode_change(MENU_ITEM_PARAMETERS)
{
    pcw_allow_videomode_change.v ^=1;
}


void menu_interface_ql_border_color(MENU_ITEM_PARAMETERS)
{
    ql_border_color++;
    if (ql_border_color==16) ql_border_color=0;
}


//menu display settings
void menu_settings_display(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_settings_display;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        //hotkeys usadas: ricglwmptez


        char string_vofile_shown[10];
        menu_tape_settings_trunc_name(vofilename,string_vofile_shown,10);


        menu_add_item_menu_inicial_format(&array_menu_settings_display,MENU_OPCION_NORMAL,menu_vofile,NULL,"Video out to file:");
        menu_add_item_menu_spanish_catalan(array_menu_settings_display,"Salida video a archivo:","Sortida video a arxiu:");
        menu_add_item_menu_sufijo_format(array_menu_settings_display," %s",string_vofile_shown);
        menu_add_item_menu_tooltip(array_menu_settings_display,"Saves the video output to a file");
        menu_add_item_menu_ayuda(array_menu_settings_display,"The generated file have raw format. You can see the file parameters "
            "on the console enabling verbose debug level to 2 minimum.\n"
            "A watermark is added to the final video, as you may see when you activate it\n"
            "Note: Gigascreen, Interlaced effects or menu windows are not saved to file."
        );

        if (menu_vofile_cond() ) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_vofile_fps,menu_vofile_cond,"[%d] FPS Video file",50/vofile_fps);
            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_vofile_insert,menu_vofile_cond,
                "Video file enabled","Archivo video activado","Arxiu video activat");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(vofile_inserted.v ? 'X' : ' ' ));
        }

        else {
                    menu_add_item_menu_separator(array_menu_settings_display);
        }



        if (!MACHINE_IS_Z88) {


            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_autodetect_rainbow,NULL,
                "Auto-detect Real Video","Autodetectar Real Video","Autodetectar Real Video");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(autodetect_rainbow.v==1 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Autodetect the need to enable Real Video");
            menu_add_item_menu_ayuda(array_menu_settings_display,"This option detects whenever is needed to enable Real Video. "
                            "On Spectrum, it detects the reading of idle bus or repeated border changes. "
                            "On ZX80/81, it detects the I register on a non-normal value when executing video display. "
        "On all machines, it also detects when loading a real tape. "
                            );
        }




        menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_rainbow,menu_display_rainbow_cond,"[%c] ~~Real Video",(rainbow_enabled.v==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_display,'r');

        menu_add_item_menu_tooltip(array_menu_settings_display,"Enable Real Video. Enabling it makes display as a real machine");
        menu_add_item_menu_ayuda(array_menu_settings_display,"Real Video makes display works as in the real machine. It uses a bit more CPU than disabling it.\n\n"
                "On Spectrum, display is drawn every scanline. "
                "It enables hi-res colour (rainbow) on the screen and on the border, Gigascreen, Interlaced, ULAplus, Spectra, Timex Video, snow effect, idle bus reading and some other advanced features. "
                "Also enables all the Inves effects.\n"
                "Disabling it, the screen is drawn once per frame (1/50) and the previous effects "
                "are not supported.\n\n"
                "On ZX80/ZX81, enables hi-res display and loading/saving stripes on the screen, and the screen is drawn every scanline.\n"
                "By disabling it, the screen is drawn once per frame, no hi-res display, and only text mode is supported.\n\n"
                "On Z88, display is drawn the same way as disabling it; it is only used when enabling Video out to file.\n\n"
                "Real Video can be enabled on all the video drivers, but on curses, stdout and simpletext (in Spectrum and Z88 machines), the display drawn is the same "
                "as on non-Real Video, but you can have idle bus support on these drivers. "
                "Curses, stdout and simpletext drivers on ZX80/81 machines do have Real Video display."
                );

        if (MACHINE_IS_TBBLUE && rainbow_enabled.v) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_tbblue_store_scanlines,NULL,"[%c] Legacy hi-color effects",(tbblue_store_scanlines.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Allow legacy hi-color effects on pixel/attribute display zone on TBBlue");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Allows you to make hi-res effects on pixel/attribute display zone on TBBlue, like overscan demo for example. "
                                        "It is not needed for Spectrum Next games, but needed for Timex 8x1 mode. Disabling it reduces cpu usage");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);

            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_tbblue_store_scanlines_border,NULL,"[%c] Legacy border effects",(tbblue_store_scanlines_border.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Allow legacy border effects on TBBlue");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Allows you to make hi-res effects on border zone on TBBlue, like overscan demo or load/save border stripes for example. "
                                        "It is not needed for Spectrum Next games. Disabling it reduces cpu usage");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
            /*
            Benchmark of this: compiled without optimization O2, with:
            ./configure --enable-memptr --enable-visualmem --enable-cpustats --enable-ssl
            on Mac OS X 10.15.4 iMac late 2013 2,9 GHz Intel Core i5 4 cores

            *cpu turbo x1: overscan demo.    OFF hi-color OFF border: 50 % cpu 50 FPS
             cpu turbo x1: overscan demo.    ON  hi-color OFF border: 52 % cpu 50 FPS
             cpu turbo x1: overscan demo.    ON  hi-color ON  border: 55 % cpu 50 FPS

            *cpu turbo x1: 48k basic prompt. OFF hi-color OFF border: 42 % cpu 50 FPS
             cpu turbo x1: 48k basic prompt. ON  hi-color OFF border: 44 % cpu 50 FPS
             cpu turbo x1: 48k basic prompt. ON  hi-color ON  border: 45 % cpu 50 FPS

            *cpu turbo x4: overscan demo.    OFF hi-color OFF border: 84 % cpu 50 FPS
             cpu turbo x4: overscan demo.    ON  hi-color OFF border: 78 % cpu 43 FPS
             cpu turbo x4: overscan demo.    ON  hi-color ON  border: 71 % cpu 35 FPS

            *cpu turbo x4: 48k basic prompt. OFF hi-color OFF border: 73 % cpu 50 FPS
             cpu turbo x4: 48k basic prompt. ON  hi-color OFF border: 80 % cpu 50 FPS
             cpu turbo x4: 48k basic prompt. ON  hi-color ON  border: 86 % cpu 50 FPS


            *cpu turbo x4: Poogie. OFF hi-color OFF border: 83 % cpu 50 FPS
             cpu turbo x4: Poogie. ON hi-color  OFF border: 70 % cpu 38 FPS
             cpu turbo x4: Poogie. ON hi-color  ON  border: 69 % cpu 33 FPS


            */

            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_tbblue_optimized_sprite_render,NULL,"[%c] Optimized sprite rendering",(tbblue_disable_optimized_sprites.v==0 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Enable optimized sprite rendering. Usually you don't need to disable this");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Optimized render walks on the sprite list until the last visible sprite. "
                                    "Besides, non-optimized rendering walk on the whole sprite list all the time, no matter the last visible sprite. "
                                    "Usually don't want to disable this optimization");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);

        }

        if (MACHINE_IS_TSCONF) {
                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_tsconf_vdac,NULL,"[%c] TSConf VDAC PWM",
                (tsconf_vdac_with_pwm.v ? 'X' : ' ')     );

            menu_add_item_menu_tooltip(array_menu_settings_display,"Enables full vdac colour palette or PWM style");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Full vdac colour palette gives you different colour levels for every 5 bit colour component.\n"
                    "With PWM mode it gives you 5 bit values different from 0..23, but from 24 to 31 are all set to value 255");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);


            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_tsconf_pal_depth,NULL,
                     "[%d] TSConf palette depth",tsconf_palette_depth);
            menu_add_item_menu_es_avanzado(array_menu_settings_display);




        }


        if (MACHINE_IS_CPC) {
                if (cpc_forzar_modo_video.v==0)
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_cpc_force_mode,NULL,"[ ] Force Video Mode");
                else
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_cpc_force_mode,NULL,"[%d] Force Video Mode",
                        cpc_forzar_modo_video_modo);
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
                //menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_cpc_double_vsync,NULL,"[%c] Double Vsync",(cpc_send_double_vsync.v==1 ? 'X' : ' ') );
                //menu_add_item_menu_tooltip(array_menu_settings_display,"Workaround to avoid hang on some games");
                //menu_add_item_menu_ayuda(array_menu_settings_display,"Workaround to avoid hang on some games");

                //menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_cpc_end_frame_workaround,NULL,"[%c] End frame workaround",(cpc_endframe_workaround.v==1 ? 'X' : ' ') );


        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_refresca_sin_colores,NULL,
                "Colours","Colores","Colors");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(scr_refresca_sin_colores.v==0 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Disables colours for Spectrum display");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Disables colours for Spectrum display");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);


            if (scr_refresca_sin_colores.v==0) {
                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,NULL,NULL,
                    "Show attribute grid","Mostrar rejilla atributos","Mostrar reixeta atributs");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(scr_refresca_show_attribute_grid.v ? 'X' : ' '));
                menu_add_item_menu_opcion_conmuta(array_menu_settings_display,&scr_refresca_show_attribute_grid);
                menu_add_item_menu_tooltip(array_menu_settings_display,"Show attribute grid for Spectrum display");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Show attribute grid for Spectrum display");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }

        }


        menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_interface_flash,NULL,
            "Flash","Parpadeo","Parpelleig");
        menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(disable_change_flash.v==0 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_display,"Enables or disables flash for emulated machines and also for menu interface");
        menu_add_item_menu_ayuda(array_menu_settings_display,"Enables or disables flash for emulated machines and also for menu interface");
        menu_add_item_menu_es_avanzado(array_menu_settings_display);

        if (MACHINE_IS_QL) {
            char string_proporcion[30];

            if (ql_pantalla_proporcion_real==QL_SIZE_TYPE_1_1) strcpy(string_proporcion,"1:1");
            else if (ql_pantalla_proporcion_real==QL_SIZE_TYPE_133) strcpy(string_proporcion,"4:3");
            else strcpy(string_proporcion,"1.476 (real)");

            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_interface_ql_display_proportion,NULL,
                "QL aspect ratio","QL relación aspecto","QL relació aspecte");
            menu_add_item_menu_sufijo_format(array_menu_settings_display," [%s]",string_proporcion);
            menu_add_item_menu_prefijo(array_menu_settings_display,"    ");
            menu_add_item_menu_tooltip(array_menu_settings_display,"Changes aspect ratio");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Changes aspect ratio");

            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_interface_ql_border_color,NULL,
                "QL border color","QL color border","QL color border");
            menu_add_item_menu_sufijo_format(array_menu_settings_display," [%s]",spectrum_colour_names[ql_border_color]);
            menu_add_item_menu_prefijo(array_menu_settings_display,"    ");
            menu_add_item_menu_tooltip(array_menu_settings_display,"Changes border color");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Changes border color");
        }

        if (MACHINE_HAS_VDP_9918A) {
            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_vdp_9918a_unlimited_sprites_line,NULL,
                "Unlimited sprites per line","Sprites Ilimitados por linea","Sprites ilimitats per línia");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ", (vdp_9918a_unlimited_sprites_line.v ? 'X' : ' ') );
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
        }

        if (MACHINE_IS_SMS) {
            //Corrige tambien el cuelgue del space harrier al iniciar
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_sms_disable_raster_interrupt,NULL,"[%c] Disable raster interrupt", (sms_disable_raster_interrupt.v ? 'X' : ' ') );
            menu_add_item_menu_es_avanzado(array_menu_settings_display);

            if (sms_disable_raster_interrupt.v==0) {
                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_sms_only_one_raster_int_frame,NULL,
                    "[%c] One interrupt per frame", (sms_only_one_raster_int_frame.v ? 'X' : ' ') );
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }

            //wonder boy, astro flash
            //Esto corrige tambien el cuelgue del space harrier al iniciar
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_sms_wonderboy_scroll_hack,NULL,"[%c] Fix some scrolls",
                (sms_wonderboy_scroll_hack.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_display,"Fix scroll in some games, like Astro Flash or Wonder Boy in Monster World");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Fix scroll in some games, like Astro Flash or Wonder Boy in Monster World");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
        }

        if (MACHINE_IS_MSX) {
            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_msx_loading_stripes,NULL,
                "Loading stripes","Franjas de Carga","Franges de Càrrega");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ", (msx_loading_stripes.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_display,"Simulates loading border stripes when loading from real tape");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Simulates loading border stripes when loading from real tape");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
        }



        menu_add_item_menu_separator(array_menu_settings_display);


        if (MACHINE_IS_SPECTRUM) {


            if (!MACHINE_IS_PENTAGON) {
                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_timex_video,NULL,
                    "~~Timex video modes","Modos video ~~Timex","Modes video ~~Timex");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(timex_video_emulation.v ? 'X' : ' '));
                menu_add_item_menu_shortcut(array_menu_settings_display,'t');
                menu_add_item_menu_tooltip(array_menu_settings_display,"Enables Timex Video modes");
                menu_add_item_menu_ayuda(array_menu_settings_display,"The following Timex Video modes are emulated:\n"
                "Mode 0: Video data at address 16384 and 8x8 color attributes at address 22528 (like on ordinary Spectrum)\n"
                "Mode 1: Video data at address 24576 and 8x8 color attributes at address 30720\n"
                "Mode 2: Multicolor mode: video data at address 16384 and 8x1 color attributes at address 24576\n"
                "Mode 6: Hi-res mode 512x192, monochrome.");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);

                if (timex_video_emulation.v && !MACHINE_IS_TBBLUE) {
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_timex_video_512192,NULL,"[%c] Timex Real 512x192",(timex_mode_512192_real.v ? 'X' : ' '));
                    menu_add_item_menu_tooltip(array_menu_settings_display,"Selects between real 512x192 or scaled 256x192");
                    menu_add_item_menu_ayuda(array_menu_settings_display,"Real 512x192 does not support scanline effects (it draws the display at once). "
                                "If not enabled real, it draws scaled 256x192 but does support scanline effects");
                    menu_add_item_menu_es_avanzado(array_menu_settings_display);



                    if (timex_mode_512192_real.v==0) {

                        menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_timex_ugly_hack,NULL,"[%c] Ugly hack",(timex_ugly_hack_enabled ? 'X' : ' ') );
                        menu_add_item_menu_tooltip(array_menu_settings_display,"EXPERIMENTAL feature");
                        menu_add_item_menu_ayuda(array_menu_settings_display,"EXPERIMENTAL feature");
                        menu_add_item_menu_es_avanzado(array_menu_settings_display);

                        if (timex_ugly_hack_enabled) {
                        menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_timex_force_line_512192,NULL,"[%d] Force 512x192 at",timex_ugly_hack_last_hires);
                        menu_add_item_menu_tooltip(array_menu_settings_display,"EXPERIMENTAL feature");
                        menu_add_item_menu_ayuda(array_menu_settings_display,"EXPERIMENTAL feature");
                        menu_add_item_menu_es_avanzado(array_menu_settings_display);
                        }
                    }

                }
            }
        }


        if (!MACHINE_IS_Z88) {



            if (menu_cond_realvideo() ) {


                if (MACHINE_IS_SPECTRUM) {
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_gigascreen,NULL,"[%c] ~~Gigascreen",(gigascreen_enabled.v==1 ? 'X' : ' '));
                    menu_add_item_menu_shortcut(array_menu_settings_display,'g');
                    menu_add_item_menu_tooltip(array_menu_settings_display,"Enable gigascreen colours");
                    menu_add_item_menu_ayuda(array_menu_settings_display,"Gigascreen enables more than 15 colours by combining pixels "
                            "of even and odd frames. The total number of different colours is 102");
                    menu_add_item_menu_es_avanzado(array_menu_settings_display);
                }







                if (MACHINE_IS_INVES) {
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_inves_ula_bright_error,NULL,"[%c] Inves bright error",(inves_ula_bright_error.v ? 'X' : ' '));
                    menu_add_item_menu_tooltip(array_menu_settings_display,"Emulate Inves oddity when black colour and change from bright 0 to bright 1");
                    menu_add_item_menu_ayuda(array_menu_settings_display,"Emulate Inves oddity when black colour and change from bright 0 to bright 1. "
                        "That generates a vertical line with 'bright black' colour. It's seems to happen because the 'bright' signal is always "
                        "generated on bright attributes, but when a black colour is read, the bright signal has already been fired and it has to be disabled, "
                        "this is why you can see only a small vertical line on bright black and not the entire 8x8 attribute; in fact, the vertical line "
                        "seems to be smaller than one pixel width, but ZEsarUX is emulating a one pixel width."
                        "\n"
                        "Apart from black colour, seems Inves generate other glitches with different colours and bright attributes but the behaviour "
                        "is not well know, we might need a perfect TV signal to see it"
                    );
                    menu_add_item_menu_es_avanzado(array_menu_settings_display);
                }

            }

            if (MACHINE_IS_PCW) {

                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_video_mode,NULL,
                    "Video mode","Modo video","Mode video");
                menu_add_item_menu_prefijo(array_menu_settings_display,"    ");
                menu_add_item_menu_sufijo_format(array_menu_settings_display," [%s]",(pcw_video_mode_names[pcw_video_mode]));
                menu_add_item_menu_tooltip(array_menu_settings_display,"Changes PCW Video Mode");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Changes PCW Video Mode. Possible modes are: \n"
                    "Mode 0: 720x256: Default PCW native mode, two colours\n"
                    "Mode 1: 360x256: 4 colours, like CGA. Example game to use it: Knight Lore\n"

                    "Note: seems many games, although coded for monochrome images, look nice in Mode 1, "
                    "games from Opera Soft (Livingstone Supongo, Goody, etc) seem they have the same bitmaps as the PC CGA "
                    "version so they look perfect in this mode.\n"
                    "\n"
                    "Mode 2: 180x256: 16 colours, like the full CGA 16-colour palette\n"
                    "Mode 3: 360x256: 16 colours, attributes 8x1. Example game to use it: Hundra"
                );

                if (pcw_video_mode==0) {

                    menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_black_white,NULL,
                        "Black & White monitor","Monitor Blanco y Negro","Monitor Blanc i Negre");
                    menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(pcw_black_white_display.v ? 'X' : ' '));
                }

                if (pcw_video_mode==1) {

                    menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_mode1_palette,NULL,
                        "Palette","Paleta","Paleta");
                    menu_add_item_menu_prefijo(array_menu_settings_display,"     ");
                    menu_add_item_menu_sufijo_format(array_menu_settings_display," [%d]",pcw_mode1_palette);
                }

                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_allow_videomode_change,NULL,
                    "Allow videomode changes via i/o","Permitir cambios de modo video por i/o","Permetre canvis de mode video per i/o");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c]  ",(pcw_allow_videomode_change.v ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_display,"Allow change video mode by i/o port");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Allow change video mode by i/o port");


                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_always_on,NULL,
                    "Monitor always on","Monitor simpre activo","Monitor sempre actiu");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(pcw_always_on_display.v ? 'X' : ' '));

                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_do_not_inverse,NULL,
                    "Do not allow inverse","No permitir inverso","No permetre invers");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(pcw_do_not_inverse_display.v ? 'X' : ' '));

                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_pcw_do_not_scroll,NULL,
                    "Do not allow scroll","No permitir scroll","No permetre scroll");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(pcw_do_not_scroll.v ? 'X' : ' '));
            }
        }

        //para stdout

        /*
#ifdef COMPILE_STDOUT
        if (menu_cond_stdout() ) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_stdout_simpletext_automatic_redraw,NULL,"Stdout automatic redraw: %s", (stdout_simpletext_automatic_redraw.v==1 ? "On" : "Off"));
            menu_add_item_menu_tooltip(array_menu_settings_display,"It enables automatic display redraw");
            menu_add_item_menu_ayuda(array_menu_settings_display,"It enables automatic display redraw");


            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_send_ansi,NULL,"Send ANSI Control Sequence: %s",(screen_text_accept_ansi==1 ? "On" : "Off"));

        }

#endif

        */


        if (menu_cond_zx8081_realvideo()) {

            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_autodetect_wrx,NULL,
                "Autodetect WRX","Autodetectar WRX","Autodetectar WRX");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(autodetect_wrx.v==1 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Autodetect the need to enable WRX mode on ZX80/81");
            menu_add_item_menu_ayuda(array_menu_settings_display,"This option detects whenever is needed to enable WRX. "
                                    "On ZX80/81, it detects the I register on a non-normal value when executing video display. "
            "In some cases, chr$128 and udg modes are detected incorrectly as WRX");


            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_zx8081_wrx,menu_cond_zx8081_realvideo,"[%c] ~~WRX", (wrx_present.v ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_display,'w');
            menu_add_item_menu_tooltip(array_menu_settings_display,"Enables WRX hi-res mode");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Enables WRX hi-res mode");



        }

        else {

            if (menu_cond_zx8081() ) {
                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_emulate_fast_zx8081,menu_cond_zx8081_no_realvideo,
                    "Detect fast mode","Detectar modo fast","Detectar mode fast");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ", (video_fast_mode_emulation.v==1 ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_display,"Detect fast mode and simulate it, on non-realvideo mode");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Detect fast mode and simulate it, on non-realvideo mode");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }

        }

        if (MACHINE_IS_ZX8081) {


            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_force_zx81_chr_128,NULL,
                "Force CHR$ 128","Forzar CHR$ 128","Forçar CHR$ 128");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(force_zx81_chr_128.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"When CHR$ mode used, force 128 characters, is the autodetection doesn't work");
            menu_add_item_menu_ayuda(array_menu_settings_display,"When CHR$ mode used, force 128 characters, is the autodetection doesn't work");

            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_autodetect_chroma81,NULL,
                "Autodetect Chroma81","Autodetectar Chroma81","Autodetectar Chroma81");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(autodetect_chroma81.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Autodetect Chroma81");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Detects when Chroma81 video mode is needed and enable it");


            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_chroma81,NULL,
                "Chro~~ma81","Chro~~ma81","Chro~~ma81");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(chroma81.v ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_display,'m');
            menu_add_item_menu_tooltip(array_menu_settings_display,"Enables Chroma81 colour video mode");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Enables Chroma81 colour video mode");



        }




        if (MACHINE_IS_PENTAGON) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_16c_mode,NULL,"[%c] 16C mode",(pentagon_16c_mode_available.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Enables 16C video mode support");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Enables 16C video mode support. That brings you mode 256x192x16 colour on Pentagon");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
        }

        if (menu_cond_realvideo() && MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_flash_color,NULL,
                "[%c] Flash color",(spectrum_flash_color_mode.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Enable flash color mode");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Enable flash color mode. This mode has a total of 128 colors, "
                "but there are only a few games that support it, you may find them on the ZEsarUX extras package"
                );
            menu_add_item_menu_es_avanzado(array_menu_settings_display);
        }



        if (MACHINE_IS_SPECTRUM) {


            if (!MACHINE_IS_TBBLUE) {
                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_ulaplus,NULL,"[%c] ULA~~plus",(ulaplus_presente.v ? 'X' : ' '));
                menu_add_item_menu_shortcut(array_menu_settings_display,'p');
                menu_add_item_menu_tooltip(array_menu_settings_display,"Enables ULAplus support");
                menu_add_item_menu_ayuda(array_menu_settings_display,"The following ULAplus modes are supported:\n"
                            "Mode 1: Standard 256x192 64 colours\n"
                            "Mode 3: Linear mode 128x96, 16 colours per pixel (radastan mode)\n"
                            "Mode 5: Linear mode 256x96, 16 colours per pixel (ZEsarUX mode 0)\n"
                            "Mode 7: Linear mode 128x192, 16 colours per pixel (ZEsarUX mode 1)\n"
                            "Mode 9: Linear mode 256x192, 16 colours per pixel (ZEsarUX mode 2)\n"
                );
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }


            if (!MACHINE_IS_ZXEVO) {

                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_spritechip,NULL,"[%c] ~~ZGX Sprite Chip",(spritechip_enabled.v ? 'X' : ' ') );
                menu_add_item_menu_shortcut(array_menu_settings_display,'z');
                menu_add_item_menu_tooltip(array_menu_settings_display,"Enables ZGX Sprite Chip");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Enables ZGX Sprite Chip");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);

                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_spectra,NULL,"[%c] Sp~~ectra",(spectra_enabled.v ? 'X' : ' '));
                menu_add_item_menu_shortcut(array_menu_settings_display,'e');
                menu_add_item_menu_tooltip(array_menu_settings_display,"Enables Spectra video modes");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Enables Spectra video modes. All video modes are fully emulated");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }

            if (menu_cond_realvideo() && MACHINE_IS_SPECTRUM && !MACHINE_IS_ZXEVO && !MACHINE_IS_TBBLUE)  {

                menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_snow_effect,NULL,"[%c] Snow effect", (snow_effect_enabled.v==1 ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_settings_display,"Enable snow effect on Spectrum");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Snow effect is a bug on some Spectrum models "
                    "(models except +2A and +3) that draws corrupted pixels when I register is pointed to "
                    "slow RAM.");
                    // Even on 48k models it resets the machine after some seconds drawing corrupted pixels");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);

                if (snow_effect_enabled.v==1) {
                    menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_snow_effect_margin,NULL,"[%d] Snow effect threshold",snow_effect_min_value);
                    menu_add_item_menu_es_avanzado(array_menu_settings_display);
                }
            }


        }




        if (MACHINE_IS_SPECTRUM && rainbow_enabled.v==0) {
            menu_add_item_menu_separator(array_menu_settings_display);


            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_emulate_zx8081display_spec,menu_display_settings_disp_zx8081_spectrum,
                "ZX80/81 Display on Spectrum","ZX80/81 Pantalla en Spectrum","ZX80/81 Pantalla al Spectrum");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ", (simulate_screen_zx8081.v==1 ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Simulates the resolution of ZX80/81 on the Spectrum");
            menu_add_item_menu_ayuda(array_menu_settings_display,"It makes the resolution of display on Spectrum like a ZX80/81, with no colour. "
                    "This mode is not supported with real video enabled");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);


            if (menu_display_emulate_zx8081_cond() ){
                menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_emulate_zx8081_thres,menu_display_emulate_zx8081_cond,
                    "Pixel threshold","Umbral de Pixel","Umbral de Pixel");
                menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%d] ",umbral_simulate_screen_zx8081);
                menu_add_item_menu_tooltip(array_menu_settings_display,"Pixel Threshold to draw black or white in a 4x4 rectangle, "
                        "when ZX80/81 Display on Speccy enabled");
                menu_add_item_menu_ayuda(array_menu_settings_display,"Pixel Threshold to draw black or white in a 4x4 rectangle, "
                        "when ZX80/81 Display on Speccy enabled");
                menu_add_item_menu_es_avanzado(array_menu_settings_display);
            }



        }


       menu_add_item_menu_separator(array_menu_settings_display);


        if (MACHINE_IS_SPECTRUM || MACHINE_IS_ZX8081 || MACHINE_IS_CPC) {


            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_osd_word_kb_length,NULL,
                "OSD Adv. key length","OSD Aven. tecl longitud","OSD Aven. tecl longitut");
            menu_add_item_menu_sufijo_format(array_menu_settings_display," [%d]",adventure_keyboard_key_length);
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"    ");
            menu_add_item_menu_tooltip(array_menu_settings_display,"Define the duration for every key press on the Adventure Text OSD Keyboard");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Define the duration for every key press on the Adventure Text OSD Keyboard, in 1/50 seconds (default 50)");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);

            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_osd_word_kb_finalspc,NULL,
                "OSD Adv. auto-space","OSD Aven. auto-espacio","OSD Aven. auto-espai");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(adventure_keyboard_send_final_spc ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_display,"Sends a space after every word on the Adventure Text OSD Keyboard");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Sends a space after every word on the Adventure Text OSD Keyboard");
            menu_add_item_menu_es_avanzado(array_menu_settings_display);


        }





        /*
        if (MACHINE_IS_QL) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_ql_simular_parpadeo,NULL,"[%c] QL cursor flashing", (ql_simular_parpadeo_cursor.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_display,"Simulates QL cursor flashing");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Simulates QL cursor flashing");
        }
        */

        if (MACHINE_IS_Z88 && si_complete_video_driver() ) {
            menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_settings_display_z88_shortcuts,NULL,
            "Show Z88 shortcuts","Mostrar atajos del Z88","Veure dreceres del Z88");
            menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ", (z88_hide_keys_shortcuts.v==0 ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_display,"Show Z88 shortcuts below the display");
            menu_add_item_menu_ayuda(array_menu_settings_display,"Show Z88 shortcuts below the display");
        }

        menu_add_item_menu_en_es_ca(array_menu_settings_display,MENU_OPCION_NORMAL,menu_display_ocr_23606,NULL,
            "OCR Alternate charset","OCR Caracteres alternativos","OCR Caràcters alternatius");
        menu_add_item_menu_prefijo_format(array_menu_settings_display,"[%c] ",(ocr_settings_not_look_23606.v==0 ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_display,"Tells to look for an alternate character set other than the ROM default on OCR functions");
        menu_add_item_menu_ayuda(array_menu_settings_display,"Tells to look for an alternate character set other than the ROM default on OCR functions. "
                            "It will look also for another character set which table is set on sysvar 23606/7. It may generate false positives "
                            "on some games. It's used on text drivers (curses, stdout, simpletext) but also on OCR function");
        menu_add_item_menu_es_avanzado(array_menu_settings_display);


        if (menu_display_cursesstdoutsimpletext_cond() || menu_display_aa_cond() ) {
            menu_add_item_menu_format(array_menu_settings_display,MENU_OPCION_NORMAL,menu_textdrivers_settings,NULL,"Text driver settings");
        }



        menu_add_item_menu_separator(array_menu_settings_display);

        menu_add_ESC_item(array_menu_settings_display);


        menu_add_item_menu_index_full_path(array_menu_settings_display,
            "Main Menu-> Settings-> Video-> Hardware","Menú Principal-> Opciones-> Video-> Hardware","Menú Principal-> Opcions-> Video-> Hardware");

        retorno_menu=menu_dibuja_menu(&settings_display_opcion_seleccionada,&item_seleccionado,array_menu_settings_display,
            "Video Settings","Opciones Video","Opcions Video");

        //NOTA: no llamar por numero de opcion dado que hay opciones que ocultamos (relacionadas con real video)

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {

            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}


void menu_textspeech_filter_program(MENU_ITEM_PARAMETERS)
{

    char *filtros[2];

        filtros[0]="";
        filtros[1]=0;

/*
    char string_program[PATH_MAX];
    if (textspeech_filter_program!=NULL) {
        sprintf (string_program,"%s",textspeech_filter_program);
    }

    else {
        string_program[0]=0;
    }



    int ret=menu_filesel("Select Speech Program",filtros,string_program);


    if (ret==1) {
        sprintf (menu_buffer_textspeech_filter_program,"%s",string_program);
        textspeech_filter_program=menu_buffer_textspeech_filter_program;
        textspeech_filter_program_check_spaces();
    }

    else {
        textspeech_filter_program=NULL;
    }
*/

        //guardamos directorio actual
        char directorio_actual[PATH_MAX];
        getcwd(directorio_actual,PATH_MAX);

        //Obtenemos directorio de speech program
        //si no hay directorio, vamos a rutas predefinidas
        if (textspeech_filter_program==NULL) menu_chdir_sharedfiles();
        else {
                char directorio[PATH_MAX];
                util_get_dir(textspeech_filter_program,directorio);
                //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

                //cambiamos a ese directorio, siempre que no sea nulo
                if (directorio[0]!=0) {
                        debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
                        zvfs_chdir(directorio);
                }
        }

        int ret;

        ret=menu_filesel("Select Speech Program",filtros,menu_buffer_textspeech_filter_program);
        //volvemos a directorio inicial
        zvfs_chdir(directorio_actual);


        if (ret==1) {

                textspeech_filter_program=menu_buffer_textspeech_filter_program;
                    textspeech_filter_program_check_spaces();
            }

        else {
            textspeech_filter_program=NULL;
        }



}

void menu_textspeech_stop_filter_program(MENU_ITEM_PARAMETERS)
{

        char *filtros[2];

        filtros[0]="";
        filtros[1]=0;


/*
        char string_program[PATH_MAX];
        if (textspeech_stop_filter_program!=NULL) {
                sprintf (string_program,"%s",textspeech_stop_filter_program);
        }

        else {
                string_program[0]=0;
        }



        int ret=menu_filesel("Select Stop Speech Prg",filtros,string_program);


        if (ret==1) {
                sprintf (menu_buffer_textspeech_stop_filter_program,"%s",string_program);
                textspeech_stop_filter_program=menu_buffer_textspeech_stop_filter_program;
                textspeech_stop_filter_program_check_spaces();
        }

        else {
                textspeech_stop_filter_program=NULL;
        }
*/

        //guardamos directorio actual
        char directorio_actual[PATH_MAX];
        getcwd(directorio_actual,PATH_MAX);

        //Obtenemos directorio de speech program
        //si no hay directorio, vamos a rutas predefinidas
        if (textspeech_stop_filter_program==NULL) menu_chdir_sharedfiles();
        else {
                char directorio[PATH_MAX];
                util_get_dir(textspeech_stop_filter_program,directorio);
                //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

                //cambiamos a ese directorio, siempre que no sea nulo
                if (directorio[0]!=0) {
                        debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
                        zvfs_chdir(directorio);
                }
        }

        int ret;

        ret=menu_filesel("Select Stop Speech Prg",filtros,menu_buffer_textspeech_stop_filter_program);
        //volvemos a directorio inicial
        zvfs_chdir(directorio_actual);


        if (ret==1) {

                textspeech_stop_filter_program=menu_buffer_textspeech_stop_filter_program;
                                        textspeech_stop_filter_program_check_spaces();
                        }

                else {
                        textspeech_stop_filter_program=NULL;
        }




}

void menu_textspeech_filter_timeout(MENU_ITEM_PARAMETERS)
{

       int valor;

        char string_value[3];

        sprintf (string_value,"%d",textspeech_timeout_no_enter);


        menu_ventana_scanf("Timeout (0=never)",string_value,3);

        valor=parse_string_to_number(string_value);

    if (valor<0) debug_printf (VERBOSE_ERR,"Timeout must be 0 minimum");

    else textspeech_timeout_no_enter=valor;


}

void menu_textspeech_program_wait(MENU_ITEM_PARAMETERS)
{
    textspeech_filter_program_wait.v ^=1;
}

void menu_textspeech_send_menu(MENU_ITEM_PARAMETERS)
{
        textspeech_also_send_menu.v ^=1;
}

void menu_chardetection_settings_stdout_line_witdh_space(MENU_ITEM_PARAMETERS)
{
        chardetect_line_width_wait_space.v ^=1;
}

void menu_chardetection_settings_stdout_line_witdh_dot(MENU_ITEM_PARAMETERS)
{
        chardetect_line_width_wait_dot.v ^=1;
}

void menu_chardetection_settings_stdout_line_width(MENU_ITEM_PARAMETERS)
{

        char string_width[3];

        int width;


        sprintf (string_width,"%d",chardetect_line_width);

        menu_ventana_scanf("Line width 0=no limit",string_width,3);

        width=parse_string_to_number(string_width);

        //if (width>999) {
        //        debug_printf (VERBOSE_ERR,"Invalid width %d",width);
        //        return;
        //}
        chardetect_line_width=width;

}


void menu_chardetection_settings_send_consolewindow(MENU_ITEM_PARAMETERS)
{
    textspeech_get_stdout.v ^=1;
}


#ifdef COMPILE_STDOUT
void menu_display_stdout_send_speech_debug(MENU_ITEM_PARAMETERS)
{
    scrstdout_also_send_speech_debug_messages.v ^=1;
}
#endif


void menu_textspeech(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_textspeech;
        menu_item item_seleccionado;
        int retorno_menu;

        do {



                char string_filterprogram_shown[14];
        char string_stop_filterprogram_shown[14];

        if (textspeech_filter_program!=NULL) {
                    menu_tape_settings_trunc_name(textspeech_filter_program,string_filterprogram_shown,14);
        }

        else {
        sprintf (string_filterprogram_shown,"None");
        }



                if (textspeech_stop_filter_program!=NULL) {
                        menu_tape_settings_trunc_name(textspeech_stop_filter_program,string_stop_filterprogram_shown,14);
                }

                else {
                sprintf (string_stop_filterprogram_shown,"None");
                }


                        menu_add_item_menu_inicial_format(&array_menu_textspeech,MENU_OPCION_NORMAL,menu_textspeech_filter_program,NULL,"~~Speech program [%s]",string_filterprogram_shown);
                        menu_add_item_menu_prefijo(array_menu_textspeech,"    ");
            menu_add_item_menu_shortcut(array_menu_textspeech,'s');
                    menu_add_item_menu_tooltip(array_menu_textspeech,"Specify which program to send generated text");
                    menu_add_item_menu_ayuda(array_menu_textspeech,"Specify which program to send generated text. Text is send to the program "
                        "to its standard input on Unix versions (Linux, Mac, etc) or sent as the first parameter on "
                        "Windows (MINGW) version\n"
                        "There are some script examples on speech_filters folder to run text-to-speech programs but also translation programs\n"
                        "Pressing a key on the menu (or ESC with menu closed) forces the following queded text entries to flush, and running the "
                        "Stop Program to stop the current text script.\n");


            if (textspeech_filter_program!=NULL) {

                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_textspeech_stop_filter_program,NULL,"Stop program [%s]",string_stop_filterprogram_shown);
                menu_add_item_menu_prefijo(array_menu_textspeech,"    ");

                            menu_add_item_menu_tooltip(array_menu_textspeech,"Specify a path to a program or script in charge of stopping the running speech program");
                            menu_add_item_menu_ayuda(array_menu_textspeech,"Specify a path to a program or script in charge of stopping the running speech program. If not specified, the current speech script can't be stopped");


                menu_add_item_menu_separator(array_menu_textspeech);




                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_textspeech_program_wait,NULL,"[%c] ~~Wait program to exit",(textspeech_filter_program_wait.v ? 'X' : ' ' ) );
                menu_add_item_menu_shortcut(array_menu_textspeech,'w');
                            menu_add_item_menu_tooltip(array_menu_textspeech,"Wait and pause the emulator until the Speech program returns");
                            menu_add_item_menu_ayuda(array_menu_textspeech,"Wait and pause the emulator until the Speech program returns");


                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_textspeech_send_menu,NULL,"[%c] Also send ~~menu",(textspeech_also_send_menu.v ? 'X' : ' ' ));
                menu_add_item_menu_shortcut(array_menu_textspeech,'m');
                menu_add_item_menu_tooltip(array_menu_textspeech,"Also send text menu entries to Speech program");
                menu_add_item_menu_ayuda(array_menu_textspeech,"Also send text menu entries to Speech program");

#ifdef COMPILE_STDOUT
                if (menu_cond_stdout() ) {
                            menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_display_stdout_send_speech_debug,NULL,"[%c] Also send debug messages", (scrstdout_also_send_speech_debug_messages.v==1 ? 'X' : ' '));
                            menu_add_item_menu_tooltip(array_menu_textspeech,"Also send debug messages to speech");
                            menu_add_item_menu_ayuda(array_menu_textspeech,"Also send debug messages to speech");

                }

#endif


            //Estas opciones visibles aunque no este trap print activado
            //Porque por ejemplo textspeech_get_stdout puede alterar el funcionamiento del speech en menu
            //if (chardetect_printchar_enabled.v) {
                menu_add_item_menu_separator(array_menu_textspeech);

                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,NULL,NULL,"--- Trap print to speech ---");
                menu_add_item_menu_tooltip(array_menu_textspeech,"Settings for text coming from trap print and sent to speech");
                menu_add_item_menu_ayuda(array_menu_textspeech,"Settings for text coming from trap print and sent to speech");

                    menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_chardetection_settings_stdout_line_width,NULL,"Line w~~idth [%d]",chardetect_line_width);
                    menu_add_item_menu_prefijo(array_menu_textspeech,"    ");
                menu_add_item_menu_shortcut(array_menu_textspeech,'i');
                menu_add_item_menu_tooltip(array_menu_textspeech,"The minimum characters to detect as a line text");
                menu_add_item_menu_ayuda(array_menu_textspeech,"The minimum characters to detect as a line text. Setting 0 means no limit, so "
                            "even when a carriage return is received, the text will not be sent unless a Enter "
                            "key is pressed or when timeout no enter is reached\n");


                if (chardetect_line_width!=0) {
                    menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_chardetection_settings_stdout_line_witdh_space,NULL,"[%c] End line with s~~pace",(chardetect_line_width_wait_space.v==1 ? 'X' : ' '));
                    menu_add_item_menu_shortcut(array_menu_textspeech,'p');
                    menu_add_item_menu_tooltip(array_menu_textspeech,"Text will be sent to speech when line is larger than line width and a space, comma or semicolon is detected");
                    menu_add_item_menu_ayuda(array_menu_textspeech,"Text will be sent to speech when line is larger than line width and a space, comma or semicolon is detected");


                    menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_chardetection_settings_stdout_line_witdh_dot,NULL,"[%c] End line with d~~ot",(chardetect_line_width_wait_dot.v==1 ? 'X' : ' '));
                    menu_add_item_menu_shortcut(array_menu_textspeech,'o');
                    menu_add_item_menu_tooltip(array_menu_textspeech,"Text will be sent to speech when line is larger than line width and a dot is detected");
                    menu_add_item_menu_ayuda(array_menu_textspeech,"Text will be sent to speech when line is larger than line width and a dot is detected");

                }

                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_textspeech_filter_timeout,NULL,"~~Timeout no enter [%d]",textspeech_timeout_no_enter);
                menu_add_item_menu_prefijo(array_menu_textspeech,"    ");
                menu_add_item_menu_shortcut(array_menu_textspeech,'t');
                menu_add_item_menu_tooltip(array_menu_textspeech,"After some seconds the text will be sent to the Speech program when no "
                        "new line is sent");
                menu_add_item_menu_ayuda(array_menu_textspeech,"After some seconds the text will be sent to the Speech program when no "
                        "new line is sent. 0=never. A new line could also be detected by a space, comma, semicolon or dot depending on previous choices in this menu");



                menu_add_item_menu_format(array_menu_textspeech,MENU_OPCION_NORMAL,menu_chardetection_settings_send_consolewindow,NULL,"[%c] Get stdout from script",(textspeech_get_stdout.v==1 ? 'X' : ' '));
                menu_add_item_menu_tooltip(array_menu_textspeech,"Send stdout from script to debug console window");
                menu_add_item_menu_ayuda(array_menu_textspeech,"Send stdout from script to debug console window");

            //}

        }

          menu_add_item_menu_separator(array_menu_textspeech);
                //menu_add_item_menu(array_menu_textspeech,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_textspeech);

                retorno_menu=menu_dibuja_menu_no_title_lang(&textspeech_opcion_seleccionada,&item_seleccionado,array_menu_textspeech,"Text to Speech" );



                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_chardetection_settings_trap_rst16(MENU_ITEM_PARAMETERS)
{
        chardetect_printchar_enabled.v ^=1;
}



void menu_chardetection_settings_second_trap(MENU_ITEM_PARAMETERS)
{

        char string_dir[6];

        int dir;


        sprintf (string_dir,"%d",chardetect_second_trap_char_dir);

        menu_ventana_scanf("Address (0=none)",string_dir,6);

        dir=parse_string_to_number(string_dir);

        if (dir<0 || dir>65535) {
                debug_printf (VERBOSE_ERR,"Invalid address %d",dir);
                return;
        }

        chardetect_second_trap_char_dir=dir;

}

void menu_chardetection_settings_third_trap(MENU_ITEM_PARAMETERS)
{

        char string_dir[6];

        int dir;


        sprintf (string_dir,"%d",chardetect_third_trap_char_dir);

        menu_ventana_scanf("Address (0=none)",string_dir,6);

        dir=parse_string_to_number(string_dir);

        if (dir<0 || dir>65535) {
                debug_printf (VERBOSE_ERR,"Invalid address %d",dir);
                return;
        }

        chardetect_third_trap_char_dir=dir;

}

void menu_chardetection_settings_stdout_trap_detection(MENU_ITEM_PARAMETERS)
{


        trap_char_detection_routine_number++;
        if (trap_char_detection_routine_number==TRAP_CHAR_DETECTION_ROUTINES_TOTAL) trap_char_detection_routine_number=0;

        chardetect_init_trap_detection_routine();

}

void menu_chardetection_settings_chardetect_char_filter(MENU_ITEM_PARAMETERS)
{
        chardetect_char_filter++;
        if (chardetect_char_filter==CHAR_FILTER_TOTAL) chardetect_char_filter=0;
}



void menu_chardetection_settings_second_trap_sum32(MENU_ITEM_PARAMETERS)
{

        chardetect_second_trap_sum32.v ^=1;

        //y ponemos el contador al maximo para que no se cambie por si solo
        chardetect_second_trap_sum32_counter=MAX_STDOUT_SUM32_COUNTER;


}


void menu_chardetection_settings_second_trap_range_min(MENU_ITEM_PARAMETERS)
{

        char string_dir[6];

        int dir;


        sprintf (string_dir,"%d",chardetect_second_trap_detect_pc_min);

        menu_ventana_scanf("Address",string_dir,6);

        dir=parse_string_to_number(string_dir);

        if (dir<0 || dir>65535) {
                debug_printf (VERBOSE_ERR,"Invalid address %d",dir);
                return;
        }

        chardetect_second_trap_detect_pc_min=dir;

}

void menu_chardetection_settings_second_trap_range_max(MENU_ITEM_PARAMETERS)
{

        char string_dir[6];

        int dir;


        sprintf (string_dir,"%d",chardetect_second_trap_detect_pc_max);

        menu_ventana_scanf("Address",string_dir,6);

        dir=parse_string_to_number(string_dir);

        if (dir<0 || dir>65535) {
                debug_printf (VERBOSE_ERR,"Invalid address %d",dir);
                return;
        }

        chardetect_second_trap_detect_pc_max=dir;

}




void menu_chardetection_settings_enable(MENU_ITEM_PARAMETERS)
{
    chardetect_detect_char_enabled.v ^=1;
}

void menu_chardetection_chardetect_ignore_newline(MENU_ITEM_PARAMETERS)
{
    chardetect_ignore_newline.v ^=1;
}

void menu_chardetection_chardetect_rom_number_compat(MENU_ITEM_PARAMETERS)
{
    chardetect_rom_compat_numbers.v ^=1;
}



//menu chardetection settings
void menu_chardetection_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_chardetection_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial_format(&array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_trap_rst16,NULL,"[%c] ~~Trap print", (chardetect_printchar_enabled.v==1 ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_chardetection_settings,'t');
        menu_add_item_menu_tooltip(array_menu_chardetection_settings,"It enables the emulator to show and send to speech the text sent to standard rom print call routines and non standard, generated from some games, specially text adventures");
        menu_add_item_menu_ayuda(array_menu_chardetection_settings,"It enables the emulator to show and send to speech the text sent to standard rom print call routines and generated from some games, specially text adventures. "
            "On Spectrum, ZX80, ZX81 machines, standard rom calls are RST 10H. On Z88, it traps OS_OUT and some other calls. Non standard calls are the ones indicated on Second and Third trap");


        if (chardetect_printchar_enabled.v) {

            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_chardetect_rom_number_compat,NULL,"[%c] ROM number print compat", (chardetect_rom_compat_numbers.v==1 ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Enable ROM trap compatibility for printing numbers (but not good for printing from games, like PAWS)");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Enable ROM trap compatibility for printing numbers (but not good for printing from games, like PAWS)");


            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_second_trap,NULL,"~~Second trap address [%d]",chardetect_second_trap_char_dir);
            menu_add_item_menu_prefijo(array_menu_chardetection_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_chardetection_settings,'s');
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Address of the second print routine");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Address of the second print routine");

            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_second_trap_sum32,NULL,"[%c] Second trap s~~um 32",(chardetect_second_trap_sum32.v ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_chardetection_settings,'u');
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Sums 32 to the ASCII value read");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Sums 32 to the ASCII value read");


            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_third_trap,NULL,"T~~hird trap address [%d]",chardetect_third_trap_char_dir);
            menu_add_item_menu_prefijo(array_menu_chardetection_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_chardetection_settings,'h');
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Address of the third print routine");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Address of the third print routine");

            menu_add_item_menu_separator(array_menu_chardetection_settings);


            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_chardetect_char_filter,NULL,"Char ~~filter [%s]",chardetect_char_filter_names[chardetect_char_filter]);
            menu_add_item_menu_prefijo(array_menu_chardetection_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_chardetection_settings,'f');
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Send characters to an internal filter");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Send characters to an internal filter");



            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_chardetect_ignore_newline,NULL,"[%c] ~~Ignore new line character", (chardetect_ignore_newline.v==1 ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Just ignore new line characters");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Just ignore new line characters");

        }

        menu_add_item_menu_separator(array_menu_chardetection_settings);



        menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_enable,NULL,"[%c] Enable 2nd trap ~~detection",(chardetect_detect_char_enabled.v ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_chardetection_settings,'d');
        menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Enable char detection method to guess Second Trap address");
        menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Enable char detection method to guess Second Trap address");





        if (chardetect_detect_char_enabled.v) {


            menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_stdout_trap_detection,NULL,"Detect ~~routine [%s]",trap_char_detection_routines_texto[trap_char_detection_routine_number]);
            menu_add_item_menu_prefijo(array_menu_chardetection_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_chardetection_settings,'r');
            menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Selects method for second trap character routine detection");
            menu_add_item_menu_ayuda(array_menu_chardetection_settings,"This function enables second trap character routine detection for programs "
                "that does not use RST16 calls to ROM for printing characters, on Spectrum models. "
                "It tries to guess where the printing "
                "routine is located and set Second Trap address when it finds it. This function has some pre-defined known "
                "detection call printing routines (for example AD Adventures) and one other totally automatic method, "
                "which first tries to find automatically an aproximate range where the routine is, and then, "
                "it finds which routine is, trying all on this list. "
                "This automatic method "
                "makes writing operations a bit slower (only while running the detection routine)");


            if (trap_char_detection_routine_number!=TRAP_CHAR_DETECTION_ROUTINE_AUTOMATIC && trap_char_detection_routine_number!=TRAP_CHAR_DETECTION_ROUTINE_NONE)  {
                menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_second_trap_range_min,NULL,"Mi~~n address [%d]",chardetect_second_trap_detect_pc_min);
                menu_add_item_menu_prefijo(array_menu_chardetection_settings,"     ");
                menu_add_item_menu_shortcut(array_menu_chardetection_settings,'n');
                menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Lower address limit to find character routine");
                menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Lower address limit to find character routine");


                menu_add_item_menu_format(array_menu_chardetection_settings,MENU_OPCION_NORMAL,menu_chardetection_settings_second_trap_range_max,NULL,"Ma~~x address [%d]",chardetect_second_trap_detect_pc_max);
                menu_add_item_menu_prefijo(array_menu_chardetection_settings,"     ");
                menu_add_item_menu_shortcut(array_menu_chardetection_settings,'x');
                menu_add_item_menu_tooltip(array_menu_chardetection_settings,"Higher address limit to find character routine");
                menu_add_item_menu_ayuda(array_menu_chardetection_settings,"Higher address limit to find character routine");
            }


        }







        menu_add_item_menu_separator(array_menu_chardetection_settings);
        //menu_add_item_menu(array_menu_chardetection_settings,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_chardetection_settings);

        retorno_menu=menu_dibuja_menu_no_title_lang(&chardetection_settings_opcion_seleccionada,&item_seleccionado,array_menu_chardetection_settings,"Print char traps" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_accessibility_menu_high_contrast(MENU_ITEM_PARAMETERS)
{

    int indice=menu_get_gui_index_by_name("Clean");
    if (indice<0) {
        debug_printf(VERBOSE_ERR,"Invalid gui style");
        return;
    }

    menu_interface_change_gui_style_apply(indice);

    menu_generic_message_splash("Set high contrast style","OK. Style applied");


}

void menu_accessibility_menu_big_font(MENU_ITEM_PARAMETERS)
{
    menu_char_width=16;

    menu_char_height=16;

    menu_interface_charwidth_after_width_change();

    menu_generic_message_splash("Set big font","OK. Big font applied");
}

void menu_accessibility_menu_zxdesktop_clean(MENU_ITEM_PARAMETERS)
{
    //color solido
    menu_ext_desktop_fill=0;
    //y color blanco
    menu_ext_desktop_fill_first_color=7;
    //y sin fondo scr
    zxdesktop_draw_scrfile_enabled=0;


    menu_generic_message_splash("DAVID Desktop clean fill","OK. Clean DAVID Desktop applied");
}


void menu_accessibility_menu_zxdesktop_button_boxes(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_disable_box_upper_buttons.v=0;
    menu_ext_desktop_disable_box_lower_buttons.v=0;

    //Y no transparentes botones e iconos
    menu_ext_desktop_transparent_upper_buttons.v=0;
    menu_ext_desktop_transparent_lower_buttons.v=0;
    menu_ext_desktop_transparent_configurable_icons.v=0;


    menu_generic_message_splash("DAVID Desktop buttons","OK. Enabled boxes and disable transparency on DAVID Desktop buttons and icons");
}

void menu_accessibility_menu_hotkeys(MENU_ITEM_PARAMETERS)
{
    menu_force_writing_inverse_color.v=1;

    menu_generic_message_splash("Force hotkeys","OK. Forced hotkeys");
}

void menu_accessibility_menu_disable_back(MENU_ITEM_PARAMETERS)
{
    menu_interface_allow_background_windows_delete_windows();

    menu_allow_background_windows=0;

    menu_generic_message_splash("Disable background windows","OK. Disabled background windows");
}

void menu_accessibility_gray_scale(MENU_ITEM_PARAMETERS)
{
    if (screen_gray_mode) screen_gray_mode=0;
    else screen_gray_mode=7;

    menu_interface_rgb_inverse_common();
}

void menu_interface_gui_sounds(MENU_ITEM_PARAMETERS)
{
    accessibility_enable_gui_sounds.v ^=1;
}

void menu_accessibility_menu(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_high_contrast,NULL,
            "Set high ~~contrast style","Establecer estilo alto ~~contraste","Establecir estil alt ~~contrast");
        menu_add_item_menu_shortcut(array_menu_common,'c');
        menu_add_item_menu_tooltip(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");
        menu_add_item_menu_ayuda(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_big_font,NULL,
            "Set big ~~font","Establecer ~~fuente letra grande","Establir ~~font lletra gran");
        menu_add_item_menu_shortcut(array_menu_common,'f');
        menu_add_item_menu_tooltip(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");
        menu_add_item_menu_ayuda(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_hotkeys,NULL,
            "Force ~~hotkeys","Forzar ~~hotkeys","Forçar ~~hotkeys");
        menu_add_item_menu_shortcut(array_menu_common,'h');
        menu_add_item_menu_tooltip(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");
        menu_add_item_menu_ayuda(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_disable_back,NULL,
            "Disable background ~~windows","Desactivar ~~windows en background","Desactivar ~~windows en background");
        menu_add_item_menu_shortcut(array_menu_common,'w');
        menu_add_item_menu_tooltip(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");
        menu_add_item_menu_ayuda(array_menu_common,"This setting can be also be enabled/disabled from Settings-> ZX Vision menu");

        if (screen_ext_desktop_enabled) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_zxdesktop_clean,NULL,
                "Set DAVID Desktop p~~lain background","Definir fondo ~~limpio DAVID Desktop","Definir fons c~~lar DAVID Desktop");
            menu_add_item_menu_shortcut(array_menu_common,'l');
            menu_add_item_menu_tooltip(array_menu_common,"This setting can be also be enabled/disabled from Settings-> DAVID Desktop menu");
            menu_add_item_menu_ayuda(array_menu_common,"This setting can be also be enabled/disabled from Settings-> DAVID Desktop menu");

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_menu_zxdesktop_button_boxes,NULL,
                "Improve DAVID Desktop ~~object visibility","Mejorar visibilidad ~~objetos DAVID Desktop ","Millorar visibilitat ~~objectes DAVID Desktop");
            menu_add_item_menu_shortcut(array_menu_common,'o');
            menu_add_item_menu_tooltip(array_menu_common,"Affects buttons and icons. This setting can be also be enabled/disabled from Settings-> DAVID Desktop menu");
            menu_add_item_menu_ayuda(array_menu_common,"Affects buttons and icons. This setting can be also be enabled/disabled from Settings-> DAVID Desktop menu");
        }

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_inverse_video,NULL,
            "Inverse colours","Colores inversos","Colors invertits");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(inverse_video.v==1 ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Inverse Color Palette");
        menu_add_item_menu_ayuda(array_menu_common,"Inverses all the colours used on the emulator, including menu");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_accessibility_gray_scale,NULL,
            "Gray mode","Modo grises","Mode grisos");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(screen_gray_mode ? 'X' : ' ' ) );
        menu_add_item_menu_tooltip(array_menu_common,"Set Gray Palette");
        menu_add_item_menu_ayuda(array_menu_common,"Set Gray Palette to all the colours used on the emulator, including menu");

        //menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_interface_flash,NULL,"[%c] Flash enabled",(disable_change_flash.v==0 ? 'X' : ' '));
        //menu_add_item_menu_spanish_format(array_menu_common,"[%c] Parpadeo activado",(disable_change_flash.v==0 ? 'X' : ' '));


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_flash,NULL,
            "Flash","Parpadeo","Parpelleig");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(disable_change_flash.v==0 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_common,"Enables or disables flash for emulated machines and also for menu interface");
        menu_add_item_menu_ayuda(array_menu_common,"Enables or disables flash for emulated machines and also for menu interface");

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_interface_gui_sounds,NULL,
            "GUI sounds","Sonidos interfaz","Sons interfície");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(accessibility_enable_gui_sounds.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Enable sounds for GUI events");
        menu_add_item_menu_ayuda(array_menu_common,"Enable sounds for GUI events");


        //menu_add_item_menu_separator(array_menu_common);
        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_no_title_lang(&accessibility_menu_opcion_seleccionada,&item_seleccionado,array_menu_common,"GUI accessibility");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}


void menu_accessibility_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_accessibility_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {



        menu_add_item_menu_inicial_format(&array_menu_accessibility_settings,MENU_OPCION_NORMAL,menu_chardetection_settings,NULL,"~~Print char traps");
        menu_add_item_menu_spanish_catalan(array_menu_accessibility_settings,"Traps de im~~presión de caracteres","Traps d'im~~pressió de caràcters");
        menu_add_item_menu_shortcut(array_menu_accessibility_settings,'p');
        menu_add_item_menu_tooltip(array_menu_accessibility_settings,"Settings on capture print character routines");
        menu_add_item_menu_ayuda(array_menu_accessibility_settings,"Settings on capture print character routines");
        menu_add_item_menu_tiene_submenu(array_menu_accessibility_settings);


        menu_add_item_menu_en_es_ca(array_menu_accessibility_settings,MENU_OPCION_NORMAL,menu_textspeech,NULL,
            "~~Text to speech","~~Texto a voz","~~Text a veu");
        menu_add_item_menu_shortcut(array_menu_accessibility_settings,'t');
        menu_add_item_menu_tooltip(array_menu_accessibility_settings,"Specify a script or program to send all text generated, "
                                "from Spectrum display or emulator menu, "
                                "usually used on text to speech");
        menu_add_item_menu_ayuda(array_menu_accessibility_settings,"Specify a script or program to send all text generated, "
                                "from Spectrum display or emulator menu, "
                                "usually used on text to speech. "
                                "When running the script: \n"
                                "ESC means abort next executions on queue.\n"
                                "Enter means run pending execution.\n");
        menu_add_item_menu_tiene_submenu(array_menu_accessibility_settings);

        menu_add_item_menu_format(array_menu_accessibility_settings,MENU_OPCION_NORMAL,menu_accessibility_menu,NULL,"~~GUI");
        menu_add_item_menu_shortcut(array_menu_accessibility_settings,'g');
        menu_add_item_menu_tooltip(array_menu_accessibility_settings,"Settings to improve accessibility on ZEsarUX GUI");
        menu_add_item_menu_ayuda(array_menu_accessibility_settings,"Settings to improve accessibility on ZEsarUX GUI");
        menu_add_item_menu_tiene_submenu(array_menu_accessibility_settings);



        menu_add_item_menu_separator(array_menu_accessibility_settings);
        //menu_add_item_menu(array_menu_accessibility_settings,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_accessibility_settings);

        retorno_menu=menu_dibuja_menu(&accessibility_settings_opcion_seleccionada,&item_seleccionado,array_menu_accessibility_settings,
            "Accessibility Settings","Opciones Accesibilidad","Opcions Accessibilitat");




        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_zxvision_settings_advanced_enable(MENU_ITEM_PARAMETERS)
{
    menu_show_advanced_items.v ^=1;
}



#ifndef NETWORKING_DISABLED

void menu_zeng_online_server_enable_disable(MENU_ITEM_PARAMETERS)
{

    if (zeng_online_enabled) {
        disable_zeng_online();
    }

    else {
        //Si no esta ZRCP, activar tambien
        if (remote_protocol_enabled.v==0) {
            enable_and_init_remote_protocol();
        }

        enable_zeng_online();

    }


}

void menu_zeng_online_server_view_creator_passwords(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    int opcion_seleccionada=0;
    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        int i;

        int total_passwords=0;

        for (i=0;i<zeng_online_current_max_rooms;i++) {
            if (zeng_online_rooms_list[i].created) {
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"Room %d Pass: %s",
                    i,zeng_online_rooms_list[i].creator_password);
                total_passwords++;

            }
        }

        if (!total_passwords) {
            menu_add_item_menu(array_menu_common,"No created rooms",MENU_OPCION_NORMAL,NULL,NULL);
        }

        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Creator room passwords");


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}

void menu_zeng_online_server_expire_rooms_without_players(MENU_ITEM_PARAMETERS)
{
    zeng_online_destroy_rooms_without_players.v ^=1;
}

void menu_zeng_online_server_allow_room_creation_from_any_ip(MENU_ITEM_PARAMETERS)
{
    zeng_online_allow_room_creation_from_any_ip.v ^=1;
}

void menu_zeng_online_server_max_rooms(MENU_ITEM_PARAMETERS)
{
    //zeng_online_current_max_rooms
    int last_room=zeng_online_get_last_used_room();
    last_room++;

    int valor=zeng_online_current_max_rooms;

    menu_ventana_scanf_numero_enhanced("Max rooms",&valor,5,+1,1,ZENG_ONLINE_MAX_ROOMS,0);

    if (valor<last_room) {
        menu_error_message("Limit can't be less than the highest created room");
        return;
    }

    zeng_online_current_max_rooms=valor;
}

void menu_zeng_online_server_max_players_per_room(MENU_ITEM_PARAMETERS)
{

    menu_ventana_scanf_numero_enhanced("Max players per room",&zeng_online_current_max_players_per_room,4,+1,1,ZENG_ONLINE_MAX_PLAYERS_PER_ROOM,0);

}

void menu_zeng_online_server_allow_zrcp_only_zeng_online(MENU_ITEM_PARAMETERS)
{
    zeng_online_server_allow_zrcp_only_zeng_online.v ^=1;
}

void menu_zeng_online_server(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_enable_disable,NULL,
            "Enable ~~Server","Activar ~~Servidor","Activar ~~Servidor");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zeng_online_enabled ? 'X' : ' ' ));
        menu_add_item_menu_shortcut(array_menu_common,'s');

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_view_creator_passwords,NULL,
            "    View creator room ~~passwords","    Ver ~~passwords creación habitaciones","    Veure ~~passwords creació habitacions");
        menu_add_item_menu_shortcut(array_menu_common,'p');
        menu_add_item_menu_genera_ventana(array_menu_common);

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_expire_rooms_without_players,NULL,
            "Destroy rooms without players","Destruir habitaciones sin jugadores","Destruir habitacions sense jugadors");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zeng_online_destroy_rooms_without_players.v ? 'X' : ' ' ));

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_allow_room_creation_from_any_ip,NULL,
            "Allow room creation from any ip","Permitir crear habitaciones desde cualquier ip","Permetre crear habitacions desde qualsevol ip");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zeng_online_allow_room_creation_from_any_ip.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"If room creation is allowed from any source ip");
        menu_add_item_menu_ayuda(array_menu_common,"If room creation is allowed from any source ip. Creation from localhost is always allowed");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_max_rooms,NULL,
            "Maximum rooms","Máximo habitaciones","Màxim habitacions");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",zeng_online_current_max_rooms);
        menu_add_item_menu_prefijo(array_menu_common,"    ");


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_max_players_per_room,NULL,
            "Default max players per room","Max jugadores por hab. defecto","Max jugadors per hab. defecte");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",zeng_online_current_max_players_per_room);
        menu_add_item_menu_prefijo(array_menu_common,"    ");



        if (zeng_online_enabled) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server_allow_zrcp_only_zeng_online,NULL,
                "Allow only ZRCP ZENG Online commands","Solo permitir comandos ZRCP de ZENG Online","Només permetre comandes ZRCP de ZENG Online");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(zeng_online_server_allow_zrcp_only_zeng_online.v ? 'X' : ' ' ));
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_no_title_lang(&zeng_online_server_opcion_seleccionada,&item_seleccionado,array_menu_common,"ZENG Online Server");


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}

void menu_debug_configuration_remoteproto_port(MENU_ITEM_PARAMETERS)
{
    char string_port[6];
    int port;

    sprintf (string_port,"%d",remote_protocol_port);

    menu_ventana_scanf("Port",string_port,6);

    if (string_port[0]==0) return;

    else {
            port=parse_string_to_number(string_port);

            if (port<1 || port>65535) {
                                debug_printf (VERBOSE_ERR,"Invalid port %d",port);
                                return;
            }

            //Si esta habilitado, reiniciamos ZRCP
            if (remote_protocol_enabled.v) {
                debug_printf(VERBOSE_DEBUG,"Restart ZRCP");
                end_remote_protocol();
            }

            remote_protocol_port=port;

            if (remote_protocol_enabled.v) {
                init_remote_protocol();
            }
    }

}

void menu_debug_configuration_remoteproto_prompt(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf("ZRCP prompt",remote_prompt_command_string,REMOTE_MAX_PROMPT_LENGTH);

    //Si se deja en blanco, restaurar por defecto
    if (remote_prompt_command_string[0]==0) strcpy(remote_prompt_command_string,"command");
}

void menu_debug_configuration_remoteproto(MENU_ITEM_PARAMETERS)
{
    if (remote_protocol_enabled.v) {
        end_remote_protocol();
        remote_protocol_enabled.v=0;
    }

    else {
        enable_and_init_remote_protocol();
    }
}

void menu_network_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL, menu_debug_configuration_remoteproto,NULL,
            "ZRCP Remote protocol","ZRCP protocolo Remoto","ZRCP protocol Remot");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(remote_protocol_enabled.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_common,"Enables or disables ZEsarUX remote command protocol (ZRCP)");
        menu_add_item_menu_ayuda(array_menu_common,"Enables or disables ZEsarUX remote command protocol (ZRCP)");
        menu_add_item_menu_shortcut(array_menu_common,'r');


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL, menu_debug_configuration_remoteproto_port,NULL,
            "ZRCP ~~port","~~Puerto ZRCP","~~Port ZRCP");
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",remote_protocol_port );
        menu_add_item_menu_tooltip(array_menu_common,"Changes remote command protocol port");
        menu_add_item_menu_ayuda(array_menu_common,"Changes remote command protocol port");
        menu_add_item_menu_shortcut(array_menu_common,'p');

        char string_prompt[20];
        menu_tape_settings_trunc_name(remote_prompt_command_string,string_prompt,20);
        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL, menu_debug_configuration_remoteproto_prompt,NULL,
            "ZRCP pro~~mpt","ZRCP pro~~mpt","ZRCP pro~~mpt");
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_sufijo_format(array_menu_common," [%s]",string_prompt );
        menu_add_item_menu_tooltip(array_menu_common,"Changes remote command protocol prompt");
        menu_add_item_menu_ayuda(array_menu_common,"Changes remote command protocol prompt");
        menu_add_item_menu_shortcut(array_menu_common,'m');


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL, NULL,NULL,
            "ZRCP Linemode Telnet","ZRCP Linemode Telnet","ZRCP Linemode Telnet");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(remote_protocol_char_mode.v ? 'X' : ' ' ) );
        menu_add_item_menu_opcion_conmuta(array_menu_common,&remote_protocol_char_mode);
        menu_add_item_menu_tooltip(array_menu_common,"Enables Linemode Telnet (char mode) connection");
        menu_add_item_menu_ayuda(array_menu_common,"Enables Linemode Telnet (char mode) connection");


        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_zeng_online_server,NULL,"ZENG Online Server");
        menu_add_item_menu_tooltip(array_menu_common,"Setup ZEsarUX Network Gaming Online server");
        menu_add_item_menu_ayuda(array_menu_common,"ZEsarUX Network Gaming protocol Online (ZENG Online) allows you to play to any emulated game, using two or more ZEsarUX instances, "
            "located each one on any part of the world or in a local network.\n"
            "It's similar to ZENG but uses a central online server\n"
        );
        menu_add_item_menu_tiene_submenu(array_menu_common);


        menu_add_item_menu_separator(array_menu_common);
        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Network Settings","Menú Principal-> Opciones-> Opciones Red","Menú Principal-> Opcions-> Opcions Xarxa");

        retorno_menu=menu_dibuja_menu(&network_settings_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Network Settings","Opciones Red","Opcions Xarxa" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}
#endif

void menu_settings_danger_zone_timer_set_parm(char *t)
{

    timer_change(t);

}

void menu_settings_danger_zone_timer_set_auto(MENU_ITEM_PARAMETERS)
{
    menu_settings_danger_zone_timer_set_parm("");
}

void menu_settings_danger_zone_timer_set_usleep(MENU_ITEM_PARAMETERS)
{
    menu_settings_danger_zone_timer_set_parm("usleep");
}

void menu_settings_danger_zone_timer_set_date(MENU_ITEM_PARAMETERS)
{
    menu_settings_danger_zone_timer_set_parm("date");
}

void menu_settings_danger_zone_timer_set_sdl(MENU_ITEM_PARAMETERS)
{
    menu_settings_danger_zone_timer_set_parm("sdl");
}

void menu_settings_danger_zone_timer_set_mac(MENU_ITEM_PARAMETERS)
{
    menu_settings_danger_zone_timer_set_parm("mac");
}

void menu_settings_danger_zone_timer(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    int opcion_seleccionada=0;

    do {

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer_set_auto,NULL,"Auto");

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer_set_usleep,NULL,"Usleep");
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer_set_date,NULL,"Date");

        if (!strcmp(scr_new_driver_name,"sdl")) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer_set_sdl,NULL,"SDL");
        }

        if (!strcmp(scr_new_driver_name,"cocoa")) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer_set_mac,NULL,"Mac");
        }

        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Timer" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                //Volver a menu anterior
                return;
            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}



void menu_settings_danger_zone(MENU_ITEM_PARAMETERS)
{

    //No mostrar este mensaje si estamos en un full rescan del indice de busqueda
    if (!menu_dibuja_menu_recorrer_menus) {
        menu_warn_message("This is DANGER ZONE. Be careful when changing these settings, as ZEsarUX may stop working properly!!! You have been warned");
    }

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {
        char timer_name[TIMER_MAX_NAME];
        if (!timer_user_preferred[0]) strcpy(timer_name,"Auto");
        else strcpy(timer_name,timer_user_preferred);

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,menu_settings_danger_zone_timer,NULL,"Preferred Timer");
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_sufijo_format(array_menu_common," [%s]",timer_name);
        menu_add_item_menu_genera_ventana(array_menu_common);
        menu_add_item_menu_se_cerrara(array_menu_common);

        if (!timer_user_preferred[0]) {
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"Timer priority list:");
            menu_add_item_menu_prefijo_format(array_menu_common,"    ");


            int i;

            for (i=0;i<TIMER_LIST_MAX_SIZE && available_timers[i].timer!=TIMER_END;i++) {
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,available_timers[i].name);
                menu_add_item_menu_prefijo_format(array_menu_common,"     ");
            }



        }

        char current_timer_name[TIMER_MAX_NAME];
        int pos=timer_find(available_timers,timer_selected);

        if (pos>=0) {
            strcpy(current_timer_name,available_timers[pos].name);
        }
        else {
            //Esto no deberia pasar
            strcpy(current_timer_name,"unknown");
        }


        menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"Current Timer");
        menu_add_item_menu_prefijo_format(array_menu_common,"    ");
        menu_add_item_menu_sufijo_format(array_menu_common," [%s]",current_timer_name);


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings-> Danger Zone","Menú Principal-> Opciones-> Danger Zone","Menú Principal-> Opcions-> Danger Zone");

        retorno_menu=menu_dibuja_menu(&settings_danger_zone_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Danger Zone","Danger Zone","Danger Zone" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




//menu settings
void menu_settings(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_settings;
    menu_item item_seleccionado;
    int retorno_menu;

        do {


        menu_add_item_menu_inicial(&array_menu_settings,"~~Accessibility",MENU_OPCION_NORMAL,menu_accessibility_settings,NULL);
        menu_add_item_menu_spanish_catalan(array_menu_settings,"~~Accesibilidad","~~Accessibilitat");
        menu_add_item_menu_shortcut(array_menu_settings,'a');
        menu_add_item_menu_tooltip(array_menu_settings,"Accessibility settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Accessibility settings, to use text-to-speech facilities on ZEsarUX menu and games");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        if_zxvision_topbar_menu_will_not_have_title(array_menu_settings);

        /*
        Movido a settings->hardware
        menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_audio,NULL,"A~~udio");
        menu_add_item_menu_shortcut(array_menu_settings,'u');
        menu_add_item_menu_tooltip(array_menu_settings,"Audio settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Audio settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        */

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_config_file,NULL,
            "Configu~~ration file","Archivo configu~~ración","Arxiu configu~~ració");
        menu_add_item_menu_shortcut(array_menu_settings,'r');
        menu_add_item_menu_tooltip(array_menu_settings,"Configuration file");
        menu_add_item_menu_ayuda(array_menu_settings,"Configuration file");
        menu_add_item_menu_tiene_submenu(array_menu_settings);

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_danger_zone,NULL,
            "Danger Zone","Danger Zone","Danger Zone");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);

        /*menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_cpu_settings,NULL,"~~CPU");
        menu_add_item_menu_shortcut(array_menu_settings,'c');
            menu_add_item_menu_tooltip(array_menu_settings,"Change some CPU settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Change some CPU settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);*/

        menu_add_item_menu(array_menu_settings,"D~~ebug",MENU_OPCION_NORMAL,menu_settings_debug,NULL);
        menu_add_item_menu_shortcut(array_menu_settings,'e');
        menu_add_item_menu_tooltip(array_menu_settings,"Debug settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Debug settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);



        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_external_tools_config,NULL,
            "E~~xternal tools paths","Rutas utilidades e~~xternas","Rutes utilitats e~~xternes");
        menu_add_item_menu_shortcut(array_menu_settings,'x');
        menu_add_item_menu_tooltip(array_menu_settings,"External tools paths settings");
        menu_add_item_menu_ayuda(array_menu_settings,"External tools paths settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_fileselector_settings,NULL,
            "~~File Browser","Navegador de ~~ficheros","Navegador de ~~fitxers");
        menu_add_item_menu_shortcut(array_menu_settings,'f');
        menu_add_item_menu_tooltip(array_menu_settings,"Settings for the File browser");
        menu_add_item_menu_ayuda(array_menu_settings,"These settings are related to the File Browser");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);

        //Set F keys functions
        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_hardware_set_f_functions,NULL,
            "Fu~~nction keys","Teclas de fu~~nciones","Tecles de fu~~ncions");
        menu_add_item_menu_tooltip(array_menu_settings,"Assign actions to F keys");
        menu_add_item_menu_ayuda(array_menu_settings,"Assign actions to F keys");
        menu_add_item_menu_shortcut(array_menu_settings,'n');
        menu_add_item_menu_tiene_submenu(array_menu_settings);

        //menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_window_settings,NULL,"ZEsarUX ~~Window");
        menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_general_settings,NULL,"~~General");
        menu_add_item_menu_shortcut(array_menu_settings,'g');
        menu_add_item_menu_tooltip(array_menu_settings,"These settings are related to the ZEsarUX Window");
        menu_add_item_menu_ayuda(array_menu_settings,"These settings are related to the ZEsarUX Window");
        menu_add_item_menu_tiene_submenu(array_menu_settings);


        menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_hardware_settings,NULL,"~~Hardware");
        menu_add_item_menu_shortcut(array_menu_settings,'h');
        menu_add_item_menu_tooltip(array_menu_settings,"Other hardware settings for the running machine (not CPU or ULA)");
        menu_add_item_menu_ayuda(array_menu_settings,"Select different settings for the machine and change its behaviour (not CPU or ULA)");
        menu_add_item_menu_tiene_submenu(array_menu_settings);

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_main_window_settings,NULL,
            "Ma~~in Window", "Ventana Pr~~incipal", "Finestra Pr~~incipal");
        menu_add_item_menu_shortcut(array_menu_settings,'i');
        menu_add_item_menu_tooltip(array_menu_settings,"These settings are related to the main ZEsarUX Window");
        menu_add_item_menu_ayuda(array_menu_settings,"These settings are related to the main ZEsarUX Window");
        menu_add_item_menu_tiene_submenu(array_menu_settings);


#ifndef NETWORKING_DISABLED
        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_network_settings,NULL,"Network","Red","Xarxa");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);
#endif

        menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_osd_settings,NULL,"~~OSD");
        menu_add_item_menu_shortcut(array_menu_settings,'o');
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);


        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_smartload,NULL,
            "Smart load","Carga astuta","Càrrega astuta");
        //menu_add_item_menu_shortcut(array_menu_settings,'s');
        menu_add_item_menu_tooltip(array_menu_settings,"Smart load settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Smart load settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);


        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_snapshot,NULL,
            "~~Snapshot","In~~stantánea","In~~stantània");
        menu_add_item_menu_shortcut(array_menu_settings,'s');
        menu_add_item_menu_tooltip(array_menu_settings,"Snapshot settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Snapshot settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);

#ifndef NETWORKING_DISABLED

        //De momento todo lo que hay en el menu de Statistics requiere red, y este requiere pthreads
        //Si no hay threads, tampoco este menu

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_statistics,NULL,
            "Statistics","Estadísticas","Estadístiques");
        menu_add_item_menu_tooltip(array_menu_settings,"Statistics settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Statistics settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);
        menu_add_item_menu_es_avanzado(array_menu_settings);

#endif



        /*
        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_ula_settings,NULL,"U~~LA");
            menu_add_item_menu_shortcut(array_menu_settings,'l');
            menu_add_item_menu_tooltip(array_menu_settings,"Change some ULA settings");
            menu_add_item_menu_ayuda(array_menu_settings,"Change some ULA settings");
            menu_add_item_menu_tiene_submenu(array_menu_settings);
            menu_add_item_menu_es_avanzado(array_menu_settings);
        }
        */

        /*
        Movido a settings->hardware

        if (menu_cond_realvideo() &&
            (MACHINE_IS_SPECTRUM || MACHINE_IS_ZX8081)
        ) {

            menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_tv,NULL,
                "TV","TV","TV");
            menu_add_item_menu_tooltip(array_menu_settings,"TV settings");
            menu_add_item_menu_ayuda(array_menu_settings,"TV settings");
            menu_add_item_menu_tiene_submenu(array_menu_settings);
            menu_add_item_menu_es_avanzado(array_menu_settings);
        }


        //menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_display,NULL,
        //    "Emulated ~~Display","~~Display emulado","~~Display emulat");
        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_settings_display,NULL,
            "Vi~~deo","Vi~~deo","Vi~~deo");
        menu_add_item_menu_shortcut(array_menu_settings,'d');
        menu_add_item_menu_tooltip(array_menu_settings,"Video settings");
        menu_add_item_menu_ayuda(array_menu_settings,"Video settings");
        menu_add_item_menu_tiene_submenu(array_menu_settings);

        */

        if (scr_driver_can_ext_desktop() ) {
            menu_add_item_menu_format(array_menu_settings,MENU_OPCION_NORMAL,menu_ext_desktop_settings,NULL,"DAVID Des~~ktop");
            menu_add_item_menu_shortcut(array_menu_settings,'k');
            menu_add_item_menu_tooltip(array_menu_settings, "Extend the emulator window with additional desktop space "
                "to the right and below the emulated screen");
            menu_add_item_menu_ayuda(array_menu_settings,"DAVID Desktop (Display Augmentation for Visual Icons and Dialogs) extends "
                "the emulator's display area beyond the emulated machine's screen, providing additional space for ZX Vision windows, "
                "menus, widgets and desktop icons.");
            menu_add_item_menu_tiene_submenu(array_menu_settings);
        }


        menu_add_item_menu(array_menu_settings,"ZX ~~Vision",MENU_OPCION_NORMAL,menu_zxvision_settings,NULL);
        menu_add_item_menu_shortcut(array_menu_settings,'v');
        menu_add_item_menu_tooltip(array_menu_settings,"These settings are related to the GUI interface: ZX Vision");
        menu_add_item_menu_ayuda(array_menu_settings,"These settings are related to the GUI interface: ZX Vision");
        menu_add_item_menu_tiene_submenu(array_menu_settings);


        menu_add_item_menu_separator(array_menu_settings);

        menu_add_item_menu_en_es_ca(array_menu_settings,MENU_OPCION_NORMAL,menu_zxvision_settings_advanced_enable,NULL,
            "Show advanced options","Mostrar opciones avanzadas","Mostra les opcions avançades");
        menu_add_item_menu_prefijo_format(array_menu_settings,"[%c] ",(menu_show_advanced_items.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings,"Show or hide advanced options in menus");
        menu_add_item_menu_ayuda(array_menu_settings,"When enabled, advanced options are displayed in menus. "
                                "Disable this option to simplify the interface by hiding these options");


        menu_add_item_menu_separator(array_menu_settings);


                //menu_add_item_menu(array_menu_settings,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
        menu_add_ESC_item(array_menu_settings);

        menu_add_item_menu_index_full_path(array_menu_settings,"Main Menu-> Settings","Menú Principal-> Opciones","Menú Principal-> Opcions");

                retorno_menu=menu_dibuja_menu(&settings_opcion_seleccionada,&item_seleccionado,array_menu_settings,
                    "Settings","Opciones","Opcions");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                    //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}

void menu_snapshot_permitir_versiones_desconocidas(MENU_ITEM_PARAMETERS)
{
    snap_zx_permitir_versiones_desconocidas.v ^=1;
}


void menu_snapshot_save_version(MENU_ITEM_PARAMETERS)
{
    snap_zx_version_save++;
    if (snap_zx_version_save>CURRENT_ZX_VERSION) snap_zx_version_save=1;
}

void menu_snapshot_autosave_at_interval(MENU_ITEM_PARAMETERS)
{
    snapshot_contautosave_interval_enabled.v ^=1;

    //resetear contador
    snapshot_autosave_interval_current_counter=0;
}

void menu_snapshot_close_menu_after_smartload(MENU_ITEM_PARAMETERS)
{
    no_close_menu_after_smartload.v ^=1;
}

void menu_snapshot_autosave_at_interval_directory(MENU_ITEM_PARAMETERS)
{
    menu_storage_string_root_dir(snapshot_autosave_interval_quicksave_directory);
}

void menu_snapshot_autosave_at_interval_seconds(MENU_ITEM_PARAMETERS)
{
    char string_segundos[3];

sprintf (string_segundos,"%d",snapshot_autosave_interval_seconds);

    menu_ventana_scanf("Seconds: ",string_segundos,3);

    int valor_leido=parse_string_to_number(string_segundos);

    if (valor_leido<0 || valor_leido>999) debug_printf(VERBOSE_ERR,"Invalid interval");

    else snapshot_autosave_interval_seconds=valor_leido;
}

void menu_snapshot_autosave_at_interval_prefix(MENU_ITEM_PARAMETERS)
{
    char string_prefix[30];
    //Aunque el limite real es PATH_MAX, lo limito a 30

    sprintf (string_prefix,"%s",snapshot_autosave_interval_quicksave_name);

    menu_ventana_scanf("Name prefix: ",string_prefix,30);

    if (string_prefix[0]==0) return;

    strcpy(snapshot_autosave_interval_quicksave_name,string_prefix);
}

void menu_snapshot_sna_set_machine(MENU_ITEM_PARAMETERS)
{
    sna_setting_no_change_machine.v ^=1;
}

void menu_snapshot_settings_compressed_zsf(MENU_ITEM_PARAMETERS)
{
    zsf_force_uncompressed ^=1;
}

void menu_snapshot_autosave_exit(MENU_ITEM_PARAMETERS)
{
    autosave_snapshot_on_exit.v ^=1;
}

void menu_snapshot_autoload_start(MENU_ITEM_PARAMETERS)
{
        autoload_snapshot_on_start.v ^=1;
}


void menu_snapshot_autosnap_path(MENU_ITEM_PARAMETERS)
{
    menu_storage_string_root_dir(autosave_snapshot_path_buffer);
}

void menu_settings_snapshot_sync_to_z88_clock(MENU_ITEM_PARAMETERS)
{
    sync_clock_to_z88.v ^=1;
}

void menu_snapshot_settings_rom_zsf(MENU_ITEM_PARAMETERS)
{
    zsf_snap_save_rom.v ^=1;
}

void menu_snapshot_automount_esxdos_nex(MENU_ITEM_PARAMETERS)
{
    automount_esxdos_nex.v ^=1;
}

void menu_settings_snapshot(MENU_ITEM_PARAMETERS)
{

    menu_item *array_menu_settings_snapshot;
    menu_item item_seleccionado;
    int retorno_menu;

    do {


            //hotkeys usados: uvctslpinrh
            char string_autosave_interval_prefix[16];
            menu_tape_settings_trunc_name(snapshot_autosave_interval_quicksave_name,string_autosave_interval_prefix,16);

            char string_autosave_interval_path[16];
            menu_tape_settings_trunc_name(snapshot_autosave_interval_quicksave_directory,string_autosave_interval_path,16);




        menu_add_item_menu_en_es_ca_inicial(&array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_settings_compressed_zsf,NULL,
            "~~Compressed ZSF","ZSF ~~Comprimido","ZSF ~~Comprimit");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(zsf_force_uncompressed ? ' ' : 'X') );
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'c');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Setting to save compressed ZSF files or not");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Setting to save compressed ZSF files or not");

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,NULL,NULL,
            "ZSF save Screen","ZSF grabar Pantalla","ZSF gravar Pantalla");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(zsf_snap_save_scr.v ? 'X' : ' ') );
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Add SCR image file for non Spectrum machines in saved ZSF snapshot");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Add SCR image file for non Spectrum machines in saved ZSF snapshot");
        menu_add_item_menu_opcion_conmuta(array_menu_settings_snapshot,&zsf_snap_save_scr);

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_settings_rom_zsf,NULL,
            "ZSF save R~~OM","ZSF grabar R~~OM","ZSF gravar R~~OM");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(zsf_snap_save_rom.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'o');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Include ROM contents in saved ZSF snapshot");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Include ROM contents in saved ZSF snapshot. Useful when running custom roms. "
            "Only available for Spectrum/Clones models 16k/48k/128k/+2/+2A/+3");

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_sna_set_machine,NULL,
            "Set ~~machine snap load","Cambio ~~máquina al cargar snap","Canvi ~~màquina al carregar snap");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(sna_setting_no_change_machine.v ? ' ' : 'X'));
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'m');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"If machine is reset to 48k/128k when loading a .sna or .z80 snapshot file");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"If machine is reset to 48k/128k when loading a .sna or .z80 snapshot file.\n"
            "Disabling it, the .sna snapshot is loaded but the machine is not changed, so it allows to load, for example, a 48k snapshot on a Prism machine, or TBBlue, or any Spectrum machine different than 48/128.\n"
            "If current machine is not a Spectrum, loading a .sna snapshot will always switch to 48k/128k.\n"
            "This setting only applies to .sna snapshots, but not to .z80, .zx, or any other snapshot type."
        );

        if (MACHINE_IS_TBBLUE) {
            menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_automount_esxdos_nex,NULL,
                "Automount esxdos path on load .nex","Automontar ruta esxdos al cargar .nex","Automuntar ruta esxdos al carregar .nex");
            menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(automount_esxdos_nex.v ? 'X' : ' '));
            menu_add_item_menu_tooltip(array_menu_settings_snapshot,"When opening .nex/.snx files, mount esxdos folder");
            menu_add_item_menu_ayuda(array_menu_settings_snapshot,"When opening .nex/.snx files, mount esxdos folder"
                "This allows to load Next snapshots without having to write them on the tbblue.mmc file, because "
                "all the files where the snapshot is located will be accessible to the NextOS operating system"
            );
        }


        if (MACHINE_IS_Z88) {
            menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_settings_snapshot_sync_to_z88_clock,NULL,
            "Sync PC->Z88 clock","Sinc PC->reloj Z88","Sinc PC->rellotge Z88");
            menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ", (sync_clock_to_z88.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Sync PC clock to Z88 clock after loading a snapshot");
            menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Sync PC clock to Z88 clock after loading a snapshot");
        }


        menu_add_item_menu_separator(array_menu_settings_snapshot);


        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosave_exit,NULL,
            "Auto~~save on exit","Auto~~salvar al salir","Auto~~salvar al sortir");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(autosave_snapshot_on_exit.v ? 'X' : ' ' ) );
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'s');
         menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Saves a snapshot with the machine state when exiting ZEsarUX. Saved file is " AUTOSAVE_NAME);
         menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Saves a snapshot with the machine state when exiting ZEsarUX. Saved file is " AUTOSAVE_NAME);



        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autoload_start,NULL,
            "Auto~~load on start","Auto~~load al inicio","Auto~~load a l'inici");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(autoload_snapshot_on_start.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'l');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Loads the snapshot saved when starting ZEsarUX (previous menu item)");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Loads the snapshot saved when starting ZEsarUX (previous menu item)");



        if (autosave_snapshot_on_exit.v || autoload_snapshot_on_start.v) {
            char string_autosnap_path[14];
            menu_tape_settings_trunc_name(autosave_snapshot_path_buffer,string_autosnap_path,14);
            menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosnap_path,NULL,
                "Autosnap ~~path","Autosnap car~~peta","Autosnap car~~peta");
            menu_add_item_menu_sufijo_format(array_menu_settings_snapshot," [%s]",string_autosnap_path);
            menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"    ");
            menu_add_item_menu_shortcut(array_menu_settings_snapshot,'p');
            menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Where to save/load automatic snapshot. If not set, uses current directory");
            menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Where to save/load automatic snapshot. If not set, uses current directory");
        }



        menu_add_item_menu_separator(array_menu_settings_snapshot);



        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosave_at_interval,NULL,
            "Contsave at ~~interval","Contsave a ~~intervalo","Contsave a ~~interval");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(snapshot_contautosave_interval_enabled.v ? 'X' : ' ' ) );
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'i');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Enable continuous autosave snapshot every fixed interval");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Enable continuous autosave snapshot every fixed interval");


        if (snapshot_contautosave_interval_enabled.v) {
            menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosave_at_interval_seconds,NULL,
                "Contsave S~~econds","Contsave S~~egundos","Contsave S~~egons");
            menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%d] ",snapshot_autosave_interval_seconds);
            menu_add_item_menu_shortcut(array_menu_settings_snapshot,'e');
            menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Save snapshot every desired interval");
            menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Save snapshot every desired interval");
        }


        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosave_at_interval_prefix,NULL,
            "QS&CA P~~refix","QS&CA P~~refijo","QS&CA P~~refix");
        menu_add_item_menu_sufijo_format(array_menu_settings_snapshot," [%s]",string_autosave_interval_prefix);
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"    ");
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'r');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Name prefix for quicksave (snapshot and screen) and continous autosave snapshots");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Name prefix for quicksave (snapshot and screen) and continous autosave snapshots. The final name will be: prefix-date-hour.zsf");

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_autosave_at_interval_directory,NULL,
            "QS&CA P~~ath","QS&CA C~~arpeta","QS&CA C~~arpeta");
        menu_add_item_menu_sufijo_format(array_menu_settings_snapshot," [%s]",string_autosave_interval_path);
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"    ");
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'a');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Path to save quicksave (snapshot and screen) & continous autosave");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Path to save quicksave (snapshot and screen) & continous autosave. If not set, will use current directory");


        menu_add_item_menu_separator(array_menu_settings_snapshot);

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,NULL,NULL,
        "--- Old .ZX format ---","--- Formato .ZX antiguo ---","--- Format .ZX antic ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_permitir_versiones_desconocidas,
            NULL,"Allow U~~nknown .ZX versions","Permitir versiones .ZX desco~~nocidas","Permetre versions .ZX desco~~negudes");
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"[%c] ",(snap_zx_permitir_versiones_desconocidas.v ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'n');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Allow loading ZX Snapshots of unknown versions");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"This setting permits loading of ZX Snapshots files of unknown versions. "
            "It can be used to load snapshots saved on higher emulator versions than this one");


        menu_add_item_menu_en_es_ca(array_menu_settings_snapshot,MENU_OPCION_NORMAL,menu_snapshot_save_version,NULL,
            ".ZX ~~version on save","~~versión .ZX al grabar","~~versió .ZX al gravar");
        menu_add_item_menu_sufijo_format(array_menu_settings_snapshot," [%d]",snap_zx_version_save);
        menu_add_item_menu_prefijo_format(array_menu_settings_snapshot,"    ");
        menu_add_item_menu_shortcut(array_menu_settings_snapshot,'v');
        menu_add_item_menu_tooltip(array_menu_settings_snapshot,"Decide which kind of .ZX version file is saved");
        menu_add_item_menu_ayuda(array_menu_settings_snapshot,"Version 1,2,3 works on ZEsarUX and ZXSpectr\n"
            "Version 4 works on ZEsarUX V1.3 and higher\n"
            "Version 5 works on ZEsarUX V2 and higher\n"
        );


        menu_add_item_menu_separator(array_menu_settings_snapshot);



        menu_add_ESC_item(array_menu_settings_snapshot);

        retorno_menu=menu_dibuja_menu(&settings_snapshot_opcion_seleccionada,&item_seleccionado,array_menu_settings_snapshot,
            "Snapshot Settings","Opciones Instantánea","Opcions Instantània");

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}



void menu_settings_smartload_history_file(MENU_ITEM_PARAMETERS)
{

    char *filtros[2];

    filtros[0]="txt";
    filtros[1]=0;


    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de smartload_history_file
    if (smartload_history_file[0]) {
        char directorio[PATH_MAX];
        util_get_dir(smartload_history_file,directorio);

        //cambiamos a ese directorio, siempre que no sea nulo
        if (directorio[0]!=0) {
            debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
            zvfs_chdir(directorio);
        }

    }

    int ret=menu_filesel_save("Select History File",filtros,smartload_history_file);

    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);

    if (ret==1) {

        //Ver si archivo existe y preguntar
        if (si_existe_archivo(smartload_history_file)) {
            if (menu_confirm_yesno_texto("File exists","Append?")==0) {
                smartload_history_file[0]=0;
                return;
            }
        }

    }

    else smartload_history_file[0]=0;

}




void menu_settings_smartload(MENU_ITEM_PARAMETERS)
{

        menu_item *array_menu_common;
        menu_item item_seleccionado;
        int retorno_menu;

        do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_snapshot_close_menu_after_smartload,NULL,
            "Close menu after smartload","Cerrar menú después smartload","Tancar menú després smartload");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(no_close_menu_after_smartload.v ? ' ' : 'X'));
        menu_add_item_menu_tooltip(array_menu_common,"Closes the menu after Smartload");
        menu_add_item_menu_ayuda(array_menu_common,"Closes the menu after Smartload. If disabled, the menu is kept open but only if top menu is not enabled");


        char string_smartload_history_file_shown[18];
        menu_tape_settings_trunc_name(smartload_history_file,string_smartload_history_file_shown,18);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_smartload_history_file,NULL,
        "Smartload history file","Archivo historial smartload","Arxiu historial smartload");
        menu_add_item_menu_sufijo_format(array_menu_common," [%s]",string_smartload_history_file_shown);
        menu_add_item_menu_tooltip(array_menu_common,"Defines a file to store the history of quickload");
        menu_add_item_menu_ayuda(array_menu_common,"Defines a file to store the history of quickload");


        menu_add_item_menu_separator(array_menu_common);


        menu_add_ESC_item(array_menu_common);


        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings Menu-> Smartload",
            "Menú Principal-> Menú Opciones-> Carga astuta",
            "Menú Principal-> Menú Opcions-> Càrrega astuta");

        retorno_menu=menu_dibuja_menu(&settings_smartload_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Smart load Settings","Opciones Carga astuta","Opcions Càrrega astuta");

            if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                    //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
            }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);


}

void menu_print_text_axis(char *buffer,int button_type,int button_number)
{

    char buffer_axis[2];

    if (button_type==0) sprintf (buffer_axis,"%s","");
                                        //este sprintf se hace asi para evitar warnings al compilar

    if (button_type<0) sprintf (buffer_axis,"-");
    if (button_type>0) sprintf (buffer_axis,"+");

    sprintf(buffer,"%s%d",buffer_axis,button_number);

}



//Retorna tecla pulsada
int menu_common_wait_realjoystick_press(zxvision_window *ventana)
{
    z80_byte acumulado;



    int valor_contador_segundo_anterior;

    valor_contador_segundo_anterior=contador_segundo;

    menu_hardware_realjoystick_test_reset_last_values();

    int salir_por_boton=0;

    int tecla=0;

    do {

        menu_cpu_core_loop();
        acumulado=menu_da_todas_teclas();

        //si no hay multitarea, pausar
        if (menu_multitarea==0) {
            usleep(20000); //20 ms
        }


        //Si pulsado boton
        if (menu_info_joystick_last_button>=0 && menu_info_joystick_last_value!=0) {
            //printf ("Salir por boton\n");
            salir_por_boton=1;
        }

        //Escribir esto a cada frame
        if ( (  valor_contador_segundo_anterior!=contador_segundo) || menu_multitarea==0 || salir_por_boton) {
            valor_contador_segundo_anterior=contador_segundo;
            //printf ("Refrescando. contador_segundo=%d\n",contador_segundo);
            if (menu_multitarea==0) menu_refresca_pantalla();

            zxvision_draw_window_contents(ventana);



        }



        //Hay tecla pulsada
        if ( (acumulado & MENU_PUERTO_TECLADO_NINGUNA) !=MENU_PUERTO_TECLADO_NINGUNA ) {
            tecla=menu_get_pressed_key();


            //Si tecla no es ESC, no salir

            if (tecla!=2) {
                acumulado = MENU_PUERTO_TECLADO_NINGUNA;
            }


        }


    } while ( (acumulado & MENU_PUERTO_TECLADO_NINGUNA) ==MENU_PUERTO_TECLADO_NINGUNA && !salir_por_boton);

    menu_espera_no_tecla();

    return tecla;

}

void menu_hardware_realjoystick_event_button(MENU_ITEM_PARAMETERS)
{


    menu_espera_no_tecla();

    if (realjoystick_events_array[valor_opcion].asignado.v) {
        int opcion=menu_simple_two_choices("Event is assigned","What do you want?","Edit event","Unassign event");
        switch(opcion) {
            case 1:
                //Editar. Salimos del switch
            break;

            case 2:
                //Desasignar
                realjoystick_events_array[valor_opcion].asignado.v=0;
                return;
            break;

            default:
                //Salir con ESC
                return;
            break;
        }
    }



    zxvision_window ventana;

    int alto_ventana=3;
    int ancho_ventana=30;
    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;

    zxvision_new_window(&ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,alto_ventana-2,"Redefine event");
    zxvision_draw_window(&ventana);

    int linea=0;

    zxvision_print_string_defaults(&ventana,1,linea,"Please press the button/axis");


    int tecla=menu_common_wait_realjoystick_press(&ventana);



    if (tecla==2) {

        //No hacer nada si se sale con ESC

    }

    else {


        int button=menu_info_joystick_last_button;

        int type=menu_info_joystick_last_type;
        int value=menu_info_joystick_last_value;

        //printf("--Button %d type %d value %d\n",button,type,value);

        if (button>=0 && type>=0) {
            realjoystick_redefine_event_no_wait(valor_opcion,button,type,value);
        }
    }


    zxvision_destroy_window(&ventana);

}



//Retorna <0 si salir con ESC
int menu_joystick_event_list(void)
{

        menu_item *array_menu_joystick_event_list;
        menu_item item_seleccionado;
        int retorno_menu;

        int joystick_event_list_opcion_seleccionada=0;


        char buffer_texto[40];

        int i;
        for (i=0;i<MAX_EVENTS_JOYSTICK;i++) {

            //enum defined_f_function_ids accion=defined_f_functions_keys_array[i];

            sprintf (buffer_texto,"%s",realjoystick_event_names[i]);


            if (i==0) menu_add_item_menu_inicial_format(&array_menu_joystick_event_list,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
            else menu_add_item_menu_format(array_menu_joystick_event_list,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

        }



        menu_add_item_menu_separator(array_menu_joystick_event_list);
        menu_add_ESC_item(array_menu_joystick_event_list);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&joystick_event_list_opcion_seleccionada,&item_seleccionado,array_menu_joystick_event_list,"Select event" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {

            //Si se pulsa Enter
            return joystick_event_list_opcion_seleccionada;

        }

        else return -1;

}



void menu_hardware_realjoystick_keys_button_by_button(int indice,z80_byte caracter)
{


    zxvision_window ventana;

    int alto_ventana=3;
    int ancho_ventana=30;
    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;

    zxvision_new_window(&ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,alto_ventana-2,"Redefine key");
    zxvision_draw_window(&ventana);

    int linea=0;

    zxvision_print_string_defaults(&ventana,1,linea,"Please press the button/axis");


    int tecla=menu_common_wait_realjoystick_press(&ventana);




    if (tecla==2) {
        //No hacer nada si se sale con ESC
    }

    else {


        int button=menu_info_joystick_last_button;

        int type=menu_info_joystick_last_type;
        int value=menu_info_joystick_last_value;

        if (button>=0 && type>=0) {
            realjoystick_redefine_key_no_wait(indice,caracter,button,type,value);
        }
    }



    zxvision_destroy_window(&ventana);


}


void menu_hardware_realjoystick_keys_button(MENU_ITEM_PARAMETERS)
{

    if (realjoystick_keys_array[valor_opcion].asignado.v) {
        int opcion=menu_simple_two_choices("Key is assigned","What do you want?","Edit key","Unassign key");
        switch(opcion) {
            case 1:
                //Editar. Salimos del switch
            break;

            case 2:
                //Desasignar
                realjoystick_keys_array[valor_opcion].asignado.v=0;
                return;
            break;

            default:
                //Salir con eSC
                return;
            break;
        }
    }


    int tipo=menu_simple_two_choices("Selection type","You want to set by","Button","Event");

    if (tipo==0) return; //ESC


    z80_byte caracter;

    char buffer_caracter[2];
    buffer_caracter[0]=0;

    menu_ventana_scanf("Please write the key",buffer_caracter,2);


    caracter=buffer_caracter[0];

    if (caracter==0) {
        //no hacemos nada
        return;
    }





    if (tipo==1) { //Definir por boton

        menu_hardware_realjoystick_keys_button_by_button(valor_opcion,caracter);

    }

    if (tipo==2) { //Definir por evento
        int evento=menu_joystick_event_list();
        realjoystick_copy_event_button_key(evento,valor_opcion,caracter);
    }



}




void menu_hardware_realjoystick_clear_keys(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno_texto("Clear list","Sure?")==1) {
            realjoystick_clear_keys_array();
    }
}


void menu_hardware_realjoystick_keys(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_realjoystick_keys;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        char buffer_texto[40];
        char buffer_texto_boton[10];

        int i;
        for (i=0;i<MAX_KEYS_JOYSTICK;i++) {
            if (realjoystick_keys_array[i].asignado.v) {
                menu_print_text_axis(buffer_texto_boton,realjoystick_keys_array[i].button_type,realjoystick_keys_array[i].button);

                z80_byte c=realjoystick_keys_array[i].caracter;
                if (c>=32 && c<=126) sprintf (buffer_texto,"Button %s sends [%c]",buffer_texto_boton,c);
                else sprintf (buffer_texto,"Button %s sends [(%d)]",buffer_texto_boton,c);
            }

            else {
                sprintf(buffer_texto,"Unused entry");
            }



            if (i==0) menu_add_item_menu_inicial_format(&array_menu_hardware_realjoystick_keys,MENU_OPCION_NORMAL,menu_hardware_realjoystick_keys_button,NULL,buffer_texto);
            else menu_add_item_menu_format(array_menu_hardware_realjoystick_keys,MENU_OPCION_NORMAL,menu_hardware_realjoystick_keys_button,NULL,buffer_texto);

            menu_add_item_menu_valor_opcion(array_menu_hardware_realjoystick_keys,i);


            menu_add_item_menu_tooltip(array_menu_hardware_realjoystick_keys,"Redefine the button");
            menu_add_item_menu_ayuda(array_menu_hardware_realjoystick_keys,"Indicates which key on the Spectrum keyboard is sent when "
            "pressed the button/axis on the real joystick");
        }

        menu_add_item_menu_separator(array_menu_hardware_realjoystick_keys);
        menu_add_item_menu_format(array_menu_hardware_realjoystick_keys,MENU_OPCION_NORMAL,menu_hardware_realjoystick_clear_keys,NULL,"Clear list");


        menu_add_item_menu_separator(array_menu_hardware_realjoystick_keys);

        menu_add_ESC_item(array_menu_hardware_realjoystick_keys);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&hardware_realjoystick_keys_opcion_seleccionada,&item_seleccionado,array_menu_hardware_realjoystick_keys,"Joystick to keys" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}

void menu_hardware_realjoystick_actions_edit(MENU_ITEM_PARAMETERS)
{


    menu_espera_no_tecla();

    if (realjoystick_actions_array[valor_opcion].asignado.v) {
        int opcion=menu_simple_two_choices("Action is assigned","What do you want?","Edit action","Unassign action");
        switch(opcion) {
            case 1:
                //Editar. Salimos del switch
            break;

            case 2:
                //Desasignar
                realjoystick_actions_array[valor_opcion].asignado.v=0;
                return;
            break;

            default:
                //Salir con ESC
                return;
            break;
        }
    }



    zxvision_window ventana;

    int alto_ventana=3;
    int ancho_ventana=30;
    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;

    zxvision_new_window(&ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,alto_ventana-2,"Redefine action");
    zxvision_draw_window(&ventana);

    int linea=0;

    zxvision_print_string_defaults(&ventana,1,linea,"Please press the button/axis");


    int tecla=menu_common_wait_realjoystick_press(&ventana);



    int button=menu_info_joystick_last_button;

    int type=menu_info_joystick_last_type;
    int value=menu_info_joystick_last_value;

    int redefinir=0;

    if (tecla==2) {

        //No hacer nada si se sale con ESC

    }

    else {

        //printf("--Button %d type %d value %d\n",button,type,value);

        if (button>=0 && type>=0) {
            redefinir=1;
        }
    }


    zxvision_destroy_window(&ventana);

    if (redefinir) {
        int index_accion=realjoystick_actions_array[valor_opcion].index_accion;


        if ( (type&REALJOYSTICK_INPUT_EVENT_INIT)!=REALJOYSTICK_INPUT_EVENT_INIT) {
            debug_printf (VERBOSE_DEBUG,"redefine for button: %d type: %d value: %d",button,type,value);

            int button_type=0;


            if (type==REALJOYSTICK_INPUT_EVENT_BUTTON) {
                button_type=0;
            }

            if (type==REALJOYSTICK_INPUT_EVENT_AXIS || type==REALJOYSTICK_INPUT_EVENT_DPAD) {
                if (value<0) button_type=-1;
                else button_type=+1;
            }

            char string_button_type[2];
            if (button_type==0) string_button_type[0]=0;
            else if (button_type>0) strcpy(string_button_type,"+");
            else strcpy(string_button_type,"-");

            //printf("buscando boton %d tipo %d\n",button,type);

            //Validar que no exista ya
            //Desasignar antes
            realjoystick_actions_array[valor_opcion].asignado.v=0;

            if (realjoystick_find_if_already_defined_button_action(button,button_type)>=0) {
                debug_printf(VERBOSE_ERR,"Button/Axis %s%d already mapped",string_button_type,button);
                return;
            }

            //printf("No existe\n");

            int indice_retorno=menu_zxdesktop_set_userdef_button_func_action(index_accion);

            if (indice_retorno>=0) {

                //int existe_evento=realjoystick_find_if_already_defined_button(tabla,maximo,button,button_type);

                //if (existe_evento!=-1) {
                //	debug_printf (VERBOSE_ERR,"Button already mapped");
                //	return 0;
                //}

                realjoystick_actions_array[valor_opcion].asignado.v=1;
                realjoystick_actions_array[valor_opcion].button=button;
                realjoystick_actions_array[valor_opcion].button_type=button_type;
                realjoystick_actions_array[valor_opcion].index_accion=indice_retorno;


                //Asignar parametros extra segun el tipo de accion
                enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(indice_retorno);

                //Si es open window, mostrar lista de posibles ventanas
                if (accion==F_FUNCION_OPEN_WINDOW) {
                    int elemento=menu_zxdesktop_get_window_list();
                    if (elemento>=0) {

                        if (zxvision_known_window_is_valid_by_index(elemento)>=0) {
                            strcpy(realjoystick_actions_array[valor_opcion].parametros,
                                zxvision_known_window_names_array[elemento].nombre);

                        }


                    }
                }

            }

        }



        //Asignar parametros extra segun el tipo de accion
        //enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(indice_retorno);

        //zxdesktop_add_extra_parameters_element_action(accion,
        //    defined_f_functions_keys_array_parameters[item_seleccionado.valor_opcion], NULL);

    }

}


void menu_hardware_realjoystick_clear_actions(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno_texto("Clear list","Sure?")) {
        realjoystick_clear_actions_array();
    }
}

void menu_hardware_realjoystick_actions(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        char buffer_texto[40];
        char buffer_texto_boton[10];

        int i;

        menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_UNASSIGNED,NULL,NULL,"");

        for (i=0;i<MAX_ACTIONS_JOYSTICK;i++) {

            int index_accion=realjoystick_actions_array[i].index_accion;

            if (realjoystick_actions_array[i].asignado.v) {
                menu_print_text_axis(buffer_texto_boton,realjoystick_actions_array[i].button_type,realjoystick_actions_array[i].button);


                //enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(index_accion);

                //printf("action: %d\n",accion);

                //defined_direct_functions_array[indice_funcion].texto_funcion);

                sprintf (buffer_texto,"Button %s action %s",buffer_texto_boton,defined_direct_functions_array[index_accion].texto_funcion);
            }

            else {
                sprintf(buffer_texto,"Unused entry");
            }

            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_actions_edit,NULL,buffer_texto);
            menu_add_item_menu_valor_opcion(array_menu_common,i);
            menu_add_item_menu_tooltip(array_menu_common,"Redefine the button");
            menu_add_item_menu_ayuda(array_menu_common,"Indicates which action is triggered when "
            "pressed the button/axis on the real joystick");


            //Algunas acciones que permiten extra info
            if (realjoystick_actions_array[i].asignado.v) {
                if (
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_OPEN_WINDOW ||
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_SEND_KEYS_MENU ||
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_SET_MACHINE ||
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_DESKTOP_SNAPSHOT ||
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_DESKTOP_TAPE ||
                    defined_direct_functions_array[index_accion].id_funcion==F_FUNCION_DESKTOP_GENERIC_SMARTLOAD
                ) {
                    char string_extra_info[16];
                    menu_tape_settings_trunc_name(realjoystick_actions_array[i].parametros,string_extra_info,16);

                    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,
                        " Parameters"," Parámetros"," Paràmetres");
                    menu_add_item_menu_sufijo_format(array_menu_common,": %s",string_extra_info);
                    menu_add_item_menu_tooltip(array_menu_common,"Parameters for some actions, like window name for OpenWindow action");
                    menu_add_item_menu_ayuda(array_menu_common,"Parameters for some actions, like window name for OpenWindow action");

                    //Esto es un poco chapuza... para indicar que es Parameters, la opcion tiene bit 8 alzado
                    menu_add_item_menu_valor_opcion(array_menu_common,i | 256);
                }
            }

        }

        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_clear_actions,NULL,"Clear list");
        //para que el clear list no crea que es un item de parametros
        menu_add_item_menu_valor_opcion(array_menu_common,0);



        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings Menu-> Hardware-> Real joystick settings-> Joystick to actions",
            "Menú Principal-> Menú Opciones-> Hardware-> Opciones joystick real-> Joystick a acciones",
            "Menú Principal-> Menú Opcions-> Hardware-> Opcions joystick real-> Joystick a accions");


        retorno_menu=menu_dibuja_menu_dialogo(&hardware_realjoystick_actions_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Joystick to actions","Joystick a acciones","Joystick a accions" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //Se llama a la funcion de elegir accion o establecer extra info
            if (item_seleccionado.valor_opcion>=256) {
                //Establecer extra info
                //char defined_f_functions_keys_array_parameters[MAX_F_FUNCTIONS_KEYS][PATH_MAX]={

                int indice=item_seleccionado.valor_opcion & 0xFF;

                menu_ventana_scanf("Parameters",realjoystick_actions_array[indice].parametros,PATH_MAX);

            }

            else {

                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                    //printf ("actuamos por funcion\n");
                    item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    //Si este menu lo definimos como un menu tabulado,
                    //si hay alguna accion disparada en la que se haya pulsado ESC,
                    //no queremos que cierre este menu
                    //salir_todos_menus=0;

                }
            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_hardware_realjoystick_clear_events(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno_texto("Clear list","Sure?")==1) {
        realjoystick_clear_events_array();
    }
}


void menu_hardware_realjoystick_event(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_hardware_realjoystick_event;
        menu_item item_seleccionado;
        int retorno_menu;
        do {

                char buffer_texto[40];
                char buffer_texto_boton[10];

                int i;
                for (i=0;i<MAX_EVENTS_JOYSTICK;i++) {
                        if (realjoystick_events_array[i].asignado.v) {
                menu_print_text_axis(buffer_texto_boton,realjoystick_events_array[i].button_type,realjoystick_events_array[i].button);
                        }

                        else {
                                sprintf(buffer_texto_boton,"None");
                        }

                        sprintf (buffer_texto,"Button for %s [%s]",realjoystick_event_names[i],buffer_texto_boton);


                        if (i==0) menu_add_item_menu_inicial_format(&array_menu_hardware_realjoystick_event,MENU_OPCION_NORMAL,menu_hardware_realjoystick_event_button,NULL,buffer_texto);
                        else menu_add_item_menu_format(array_menu_hardware_realjoystick_event,MENU_OPCION_NORMAL,menu_hardware_realjoystick_event_button,NULL,buffer_texto);

                        menu_add_item_menu_valor_opcion(array_menu_hardware_realjoystick_event,i);


                        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick_event,"Redefine the action");
                        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick_event,"Redefine the action");
                }

                menu_add_item_menu_separator(array_menu_hardware_realjoystick_event);
        menu_add_item_menu_format(array_menu_hardware_realjoystick_event,MENU_OPCION_NORMAL,menu_hardware_realjoystick_clear_events,NULL,"Clear list");


                menu_add_item_menu_separator(array_menu_hardware_realjoystick_event);
                //menu_add_item_menu(array_menu_hardware_realjoystick_event,"ESC Back",MENU_OPCION_NORMAL|MENU_OPCION_ESC,NULL,NULL);
                menu_add_ESC_item(array_menu_hardware_realjoystick_event);

                retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&hardware_realjoystick_event_opcion_seleccionada,&item_seleccionado,array_menu_hardware_realjoystick_event,"Joystick to events" );



                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}


//Variables leidas desde menu para el comprobador de joystick
int menu_info_joystick_last_button;
int menu_info_joystick_last_type;
int menu_info_joystick_last_value;
int menu_info_joystick_last_index;
int menu_info_joystick_last_raw_value;


void menu_hardware_realjoystick_test_reset_last_values(void)
{
    menu_info_joystick_last_button=-1;
    menu_info_joystick_last_type=-1;
    menu_info_joystick_last_value=-1;
    menu_info_joystick_last_index=-1;
    menu_info_joystick_last_raw_value=-1;
}


//Llena string de texto con barras =====|===== segun si valor es entre -32767  y 32768
//Valor 0:      -----|-----
//Valor 32767:  -----|=====
//Valor -32767: =====|-----
//limite_barras dice cuantas barras muestra hacia la derecha o izquierda
void menu_hardware_realjoystick_test_fill_bars(int valor,char *string,int limite_barras)
{
    //Limitar valor entre -32767 y 32767
    if (valor>32767) valor=32767;
    if (valor<-32767) valor=-32767;

    //Cuantas barras hay que hacer
    int barras=(valor*limite_barras)/32767;

    if (barras<0) barras=-barras;

    //String inicial
    int i;
    for (i=0;i<limite_barras;i++) {
        string[i]='-';
        string[i+limite_barras+1]='-';
    }

    //Medio
    string[i]='|';

    //Final
    string[i+limite_barras+1]=0;


    //Y ahora llenar hacia la izquierda o derecha
    int signo=+1;
    if (valor<0) signo=-1;
    int indice=limite_barras+signo; //Nos posicionamos a la derecha o izquierda de la barra central
    for (;barras;barras--) {
        string[indice]='=';
        indice +=signo;
    }

}

//Llena string de texto con barras =====
//Valor 0:      -----
//Valor 32767:  =====
//Valor -32767: =====
//limite_barras dice cuantas barras muestra hacia la derecha o izquierda
void menu_hardware_realjoystick_test_fill_bars_dpad(int valor,char *string,int limite_barras)
{
    valor=util_get_absolute(valor);
    //Limitar valor entre 0 y 32767
    if (valor>32767) valor=32767;

    //Cuantas barras hay que hacer
    int barras=(valor*limite_barras)/32767;

    //String inicial
    int i;
    for (i=0;i<limite_barras;i++) {
        string[i]='-';
    }


    //Y ahora llenar hacia la derecha
    int indice=0;
    for (;barras;barras--) {
        string[indice]='=';
        indice++;
    }

    string[limite_barras]=0;

}


#define REALJOYSTICK_TEST_ANCHO 36
#define REALJOYSTICK_TEST_ALTO 17

void menu_hardware_realjoystick_test(MENU_ITEM_PARAMETERS)
{

    menu_espera_no_tecla();


    zxvision_window ventana;

    int alto_ventana=REALJOYSTICK_TEST_ALTO;
    int ancho_ventana=REALJOYSTICK_TEST_ANCHO;
    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;

    zxvision_new_window(&ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,alto_ventana-2,"Joystick Information");
    zxvision_draw_window(&ventana);


    z80_byte acumulado;



    int valor_contador_segundo_anterior;

    valor_contador_segundo_anterior=contador_segundo;

    menu_hardware_realjoystick_test_reset_last_values();

    int salir_por_boton=0;


    do {

        menu_cpu_core_loop();
                acumulado=menu_da_todas_teclas();

        //si no hay multitarea, pausar
        if (menu_multitarea==0) {
            usleep(20000); //20 ms
        }


        //Si es evento de salir, forzar el mostrar la info y luego salir
        if (menu_info_joystick_last_button>=0 && menu_info_joystick_last_index==REALJOYSTICK_EVENT_ESC_MENU) {
            //printf ("Salir por boton\n");
            salir_por_boton=1;
        }

        if ( ((contador_segundo%50) == 0 && valor_contador_segundo_anterior!=contador_segundo) || menu_multitarea==0 || salir_por_boton) {
            valor_contador_segundo_anterior=contador_segundo;
            //printf ("Refrescando. contador_segundo=%d\n",contador_segundo);
            if (menu_multitarea==0) menu_refresca_pantalla();


            char buffer_texto_medio[40];

            int linea=0;
            //int menu_info_joystick_last_button,menu_info_joystick_last_type,menu_info_joystick_last_value,menu_info_joystick_last_index;

            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,"Last joystick button/axis/dpad:");
            linea++;



            //printf ("nuevo evento test joystick\n");

            char buffer_type[40];
#define LONGITUD_BARRAS 14
            char fill_bars[(LONGITUD_BARRAS*2)+2];
            fill_bars[0]=0;
            if (menu_info_joystick_last_type==REALJOYSTICK_INPUT_EVENT_BUTTON) {
                strcpy(buffer_type,"Button");
            }
            else if (menu_info_joystick_last_type==REALJOYSTICK_INPUT_EVENT_AXIS) {
                strcpy(buffer_type,"Axis");
                menu_hardware_realjoystick_test_fill_bars(menu_info_joystick_last_raw_value,fill_bars,LONGITUD_BARRAS);
            }
            else if (menu_info_joystick_last_type==REALJOYSTICK_INPUT_EVENT_DPAD) {
                strcpy(buffer_type,"Dpad");
                menu_hardware_realjoystick_test_fill_bars_dpad(menu_info_joystick_last_raw_value,fill_bars,LONGITUD_BARRAS);
            }
            else strcpy(buffer_type,"Unknown");


            if (menu_info_joystick_last_button<0) strcpy(buffer_texto_medio,"Number: None");
            else sprintf (buffer_texto_medio,"Number: %d",menu_info_joystick_last_button);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            if (menu_info_joystick_last_type<0) strcpy(buffer_texto_medio,"Type: None");
            else sprintf (buffer_texto_medio,"Type: %d (%s)",menu_info_joystick_last_type,buffer_type);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);



            char buffer_event[40];
            if (menu_info_joystick_last_index>=0 && menu_info_joystick_last_index<MAX_EVENTS_JOYSTICK) {
                strcpy(buffer_event,realjoystick_event_names[menu_info_joystick_last_index]);
            }
            else {
                strcpy(buffer_event,"None");
            }


            sprintf (buffer_texto_medio,"Value: %6d",menu_info_joystick_last_raw_value);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            sprintf (buffer_texto_medio,"%s",fill_bars);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);


            sprintf (buffer_texto_medio,"Index: %d Event: %s",menu_info_joystick_last_index,buffer_event);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,"");

            sprintf (buffer_texto_medio,"Driver: %s",realjoystick_driver_name);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,"Name:");
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,realjoystick_joy_name);

            sprintf (buffer_texto_medio,"Total buttons: %d",realjoystick_total_buttons);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            sprintf (buffer_texto_medio,"Total axis: %d",realjoystick_total_axes);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

            sprintf (buffer_texto_medio,"Total dpad: %d",realjoystick_total_dpad);
            zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);

             if (!realjoystick_is_linux_native() ) {
                sprintf (buffer_texto_medio,"Autocalibrate value: %d",realjoystick_autocalibrate_value);
                zxvision_print_string_defaults_fillspc(&ventana,1,linea++,buffer_texto_medio);
            }


            zxvision_draw_window_contents(&ventana);



        }



        //Hay tecla pulsada
            if ( (acumulado & MENU_PUERTO_TECLADO_NINGUNA) !=MENU_PUERTO_TECLADO_NINGUNA ) {
                                int tecla=menu_get_pressed_key();


                //Si tecla no es ESC, no salir

                if (tecla!=2) {
                    acumulado = MENU_PUERTO_TECLADO_NINGUNA;
                }


                //Si ha salido por boton de joystick, esperar evento
                if (salir_por_boton) {
                    if (menu_multitarea==0) menu_refresca_pantalla();
                    menu_espera_no_tecla();
                }


            }


        } while ( (acumulado & MENU_PUERTO_TECLADO_NINGUNA) ==MENU_PUERTO_TECLADO_NINGUNA);



    zxvision_destroy_window(&ventana);

}


void menu_hardware_realjoystick_autocalibrate(MENU_ITEM_PARAMETERS)
{
    char string_calibrate[6];
    int valor;


    sprintf (string_calibrate,"%d",realjoystick_autocalibrate_value);

    menu_ventana_scanf("Autocalibrate value",string_calibrate,6);

    valor=parse_string_to_number(string_calibrate);


    if (valor<0 || valor>32000) {
        debug_printf (VERBOSE_ERR,"Value out of range. Minimum: 0 Maximum: 32000");
        return;
    }

    realjoystick_autocalibrate_value=valor;


}

void menu_hardware_realjoystick_set_defaults(MENU_ITEM_PARAMETERS)
{
    if (menu_confirm_yesno_texto("Set to defaults","Sure?")==1) {
        realjoystick_new_set_default_functions();
        zxvision_generic_message("Set to defaults","OK. Events, actions and keys tables set to default values");
    }
}


void menu_hardware_realjoystick_native(MENU_ITEM_PARAMETERS)
{
    no_native_linux_realjoystick.v ^=1;
    zxvision_generic_message("Linux native driver","OK. You must reopen ZEsarUX to apply this setting");
}

void menu_hardware_realjoystick_steering_enable(MENU_ITEM_PARAMETERS)
{
    realjoystick_steering_enabled.v ^=1;
}

void menu_hardware_realjoystick_steering_button(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Axis number",&realjoystick_steering_button,4,+1,0,255,0);
}

void menu_hardware_realjoystick_steering_address(MENU_ITEM_PARAMETERS)
{
    char buffer[6];
    sprintf(buffer,"%04XH",realjoystick_steering_address);

    menu_ventana_scanf("Address",buffer,6);
    realjoystick_steering_address=parse_string_to_number(buffer);
}

void menu_hardware_realjoystick_steering_min_value(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Minimum value",&realjoystick_steering_min_value,5,+1,-128,+255,0);
}

void menu_hardware_realjoystick_steering_max_value(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Maximum value",&realjoystick_steering_max_value,5,+1,-128,+255,0);
}

void menu_hardware_realjoystick_steering_center_value(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Center value",&realjoystick_steering_center_value,5,+1,-128,+255,0);
}

void menu_hardware_realjoystick_steering_inverted(MENU_ITEM_PARAMETERS)
{
    realjoystick_steering_inverted.v ^=1;
}

void menu_hardware_realjoystick_steering_two_address(MENU_ITEM_PARAMETERS)
{
    realjoystick_steering_two_addresses.v ^=1;
}

void menu_hardware_realjoystick_steering_16bit(MENU_ITEM_PARAMETERS)
{
    realjoystick_steering_16bit.v ^=1;
}

char last_steering_preset_file[PATH_MAX]="";

void menu_hardware_realjoystick_steering_load_presets(MENU_ITEM_PARAMETERS)
{
    char *filtros[2];

    filtros[0]="postconfig";
    filtros[1]=0;
    //Son archivos .postconfig pensados para cargar despues de cargar el juego,
    //porque estos del volante contienen la mayoria pokes que desactivan
    //el autoretorno del volante


    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de cinta
    //si no hay directorio, vamos a rutas predefinidas
    if (last_steering_preset_file[0]==0) {
        menu_chdir_sharedfiles();
        zvfs_chdir("steering_wheel_presets");
    }

    else {
        char directorio[PATH_MAX];
        util_get_dir(last_steering_preset_file,directorio);
        //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

        //cambiamos a ese directorio, siempre que no sea nulo
        if (directorio[0]!=0) {
            debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
            zvfs_chdir(directorio);
        }
    }


    int ret=menu_filesel("Select Config File",filtros,last_steering_preset_file);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);

    if (ret==1) {
        set_snaptape_fileoptions_init_footers();
        parse_custom_file_config(last_steering_preset_file);
        set_snaptape_fileoptions_mostrar_footer();
        menu_generic_message_splash("Load presets","Presets applied");
    }

}

void menu_hardware_realjoystick_steering(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_enable,NULL,
            "Enable steering wheel","Activar volante","Activar volant");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(realjoystick_steering_enabled.v ? 'X' : ' ' ));

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_button,NULL,
            "Axis number","Número de eje","Número del eix");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",realjoystick_steering_button);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Set the axis number assigned to wheel movement");
        menu_add_item_menu_ayuda(array_menu_common,"Set the axis number assigned to wheel movement");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_address,NULL,
            "Address","Dirección","Adreça");
        menu_add_item_menu_sufijo_format(array_menu_common," [%04XH]",realjoystick_steering_address);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Memory address where the game stores the wheel position");
        menu_add_item_menu_ayuda(array_menu_common,"Memory address where the game stores the wheel position");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_min_value,NULL,
            "Minimum value","Mínimo valor","Mínim valor");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",realjoystick_steering_min_value);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Minimum value stored on address (usually when wheel on maximum left position)");
        menu_add_item_menu_ayuda(array_menu_common,"Minimum value stored on address (usually when wheel on maximum left position)");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_max_value,NULL,
            "Maximum value","Máximo valor","Màxim valor");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",realjoystick_steering_max_value);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Maximum value stored on address (usually when wheel on maximum right position)");
        menu_add_item_menu_ayuda(array_menu_common,"Maximum value stored on address (usually when wheel on maximum right position)");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_center_value,NULL,
            "Center value","Valor Central","Valor Central");
        menu_add_item_menu_sufijo_format(array_menu_common," [%d]",realjoystick_steering_center_value);
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Center value stored on address (usually when wheel centered)");
        menu_add_item_menu_ayuda(array_menu_common,"Center value stored on address (usually when wheel centered)");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_inverted,NULL,
            "Invert steering left-right","Invertir volante izquierda-derecha","Invertir volant esquerra-dreta");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(realjoystick_steering_inverted.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"If moving wheel to the left means increase value and to the right means decrease value");
        menu_add_item_menu_ayuda(array_menu_common,"If moving wheel to the left means increase value and to the right means decrease value");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_two_address,NULL,
            "Two memory address","Dos direcciones de memoria","Dues adreçes de memoria");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(realjoystick_steering_two_addresses.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Special support for games like Chase HQ where the wheel is stored on two consecutive addresses");
        menu_add_item_menu_ayuda(array_menu_common,"Special support for games like Chase HQ where the wheel is stored on two consecutive addresses");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_16bit,NULL,
            "16 bit value","Valor de 16 bits","Valor de 16 bits");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(realjoystick_steering_16bit.v ? 'X' : ' ' ));
        menu_add_item_menu_tooltip(array_menu_common,"Special support for games like Chequered Flag that uses a 16 bit value");
        menu_add_item_menu_ayuda(array_menu_common,"Special support for games like Chequered Flag that uses a 16 bit value");


        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering_load_presets,NULL,
            "Load game presets","Cargar ajustes de juego","Carregar opcions de joc");
        menu_add_item_menu_prefijo(array_menu_common,"    ");
        menu_add_item_menu_tooltip(array_menu_common,"Load presets from .postconfig file");
        menu_add_item_menu_ayuda(array_menu_common,"Load presets from .postconfig file. .postconfig files must be loaded after loading the game, "
            "because some of them change memory values from the game (to disable steering wheel auto-return, for example)");


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);


        //Nota: si no se agrega el nombre del path del indice, se generará uno automáticamente
        menu_add_item_menu_index_full_path(array_menu_common,
            "Main Menu-> Settings Menu-> Hardware-> Real joystick settings-> Steering wheel",
            "Menú Principal-> Menú Opciones-> Hardware-> Opciones joystick real-> Volante",
            "Menú Principal-> Menú Opcions-> Hardware-> Opcions joystick real-> Volant");

        retorno_menu=menu_dibuja_menu(&hardware_realjoystick_steering_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "Steering wheel","Volante","Volant" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_hardware_realjoystick(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_realjoystick;
    menu_item item_seleccionado;
    int retorno_menu;
    do {


        menu_add_item_menu_en_es_ca_inicial(&array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_test,NULL,
            "Joystick ~~information","~~Información del joystick","~~Informació del joystick");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);
        menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'i');
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Joystick information");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Joystick information and test tool");


        if (!realjoystick_is_linux_native() ) {
            menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_autocalibrate,NULL,
                "Auto~~calibrate value","Valor Auto~~calibrado","Valor Auto~~calibrat");
            menu_add_item_menu_sufijo_format(array_menu_hardware_realjoystick," [%5d]",realjoystick_autocalibrate_value);
            menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'c');
            menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Autocalibrate value");
            menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Parameter to autocalibrate joystick axis. "
                                        "Axis values read from joystick less than n and greater than -n are considered as 0. "
                                        " Default: 16384. Not used on native linux real joystick");
        }

        //En linux, poder decir si usamos driver nativo o no

#ifdef USE_LINUXREALJOYSTICK

    menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_native,NULL,
        "Linux native driver","Linux driver nativo","Linux driver nadiu");
    menu_add_item_menu_prefijo_format(array_menu_hardware_realjoystick,"[%c] ",(no_native_linux_realjoystick.v ? ' ' : 'X'));
    menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Use or not the native linux real joystick support. Instead use the video driver joystick support (currently only SDL)");
    menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Use or not the native linux real joystick support. Instead use the video driver joystick support (currently only SDL)");

#endif

        menu_add_item_menu_separator(array_menu_hardware_realjoystick);

        menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_event,NULL,
            "Joystick to ~~events","Joystick a ~~eventos","Joystick a ~~events");
        menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'e');
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Define which events generate every button/movement of the joystick");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Define which events generate every button/movement of the joystick");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA);
        //no queremos que se cierre la ventana cuando se ha asignado un evento, dejarla abierta por si se quiere asignar mas
        //menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_actions,NULL,
            "Joystick to ~~actions","Joystick a ~~acciones","Joystick a ~~accions");
        menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'a');
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Define which actions generate every button/movement of the joystick");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Define which actions generate every button/movement of the joystick");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA);
        //no queremos que se cierre la ventana cuando se ha asignado una accion, dejarla abierta por si se quiere asignar mas
        //menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);


        menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_keys,NULL,
            "Joystick to ~~keys","Joystick a te~~klas","Joystick a te~~kles");
        menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'k');
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Define which press key generate every button/movement of the joystick");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Define which press key generate every button/movement of the joystick");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA);
        //no queremos que se cierre la ventana cuando se ha asignado una tecla, dejarla abierta por si se quiere asignar mas
        //menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);

        menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_steering,NULL,
            "S~~teering wheel","Volan~~te","Volan~~t");
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Assign an analog control on the joystick to a wheel on a game");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Assign an analog control on the joystick to a wheel on a game");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_TIENE_SUBMENU);
        menu_add_item_menu_shortcut(array_menu_hardware_realjoystick,'t');


        menu_add_item_menu_separator(array_menu_hardware_realjoystick);



        menu_add_item_menu_en_es_ca(array_menu_hardware_realjoystick,MENU_OPCION_NORMAL,menu_hardware_realjoystick_set_defaults,NULL,
            "Set events&actions&keys to default","Cambio eventos&acciones&teclas a defecto","Canvi events&tecles&accions a defecte");
        menu_add_item_menu_add_flags(array_menu_hardware_realjoystick,MENU_ITEM_FLAG_GENERA_VENTANA | MENU_ITEM_FLAG_SE_CERRARA);
        menu_add_item_menu_tooltip(array_menu_hardware_realjoystick,"Reset events & actions & keys table to default values");
        menu_add_item_menu_ayuda(array_menu_hardware_realjoystick,"Reset events & actions & keys table to default values");

        menu_add_item_menu_separator(array_menu_hardware_realjoystick);

        menu_add_ESC_item(array_menu_hardware_realjoystick);


        menu_add_item_menu_index_full_path(array_menu_hardware_realjoystick,
            "Main Menu-> Settings-> Hardware-> Real joystick","Menú Principal-> Opciones-> Hardware-> Joystick real","Menú Principal-> Opcions-> Hardware-> Joystick real");

        retorno_menu=menu_dibuja_menu(&hardware_realjoystick_opcion_seleccionada,&item_seleccionado,array_menu_hardware_realjoystick,"Real joystick","Joystick real","Joystick real");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}


void menu_tape_simulate_real_load(MENU_ITEM_PARAMETERS)
{
    tape_loading_simulate.v ^=1;

    //Al activar carga real, tambien activamos realvideo
    if (tape_loading_simulate.v==1) rainbow_enabled.v=1;
}

void menu_tape_simulate_real_load_fast(MENU_ITEM_PARAMETERS)
{
        tape_loading_simulate_fast.v ^=1;
}


int menu_tape_simulate_real_load_cond(void)
{
    return tape_loading_simulate.v==1;
}

void menu_realtape_volumen(MENU_ITEM_PARAMETERS)
{
    realtape_volumen++;
    if (realtape_volumen==16) realtape_volumen=-16;
}



void menu_tape_any_flag(MENU_ITEM_PARAMETERS)
{
    tape_any_flag_loading.v^=1;
}


void menu_standard_to_real_tape_fallback(MENU_ITEM_PARAMETERS)
{
    standard_to_real_tape_fallback.v ^=1;

}

/*
void menu_realtape_accelerate_realtape_loaders(MENU_ITEM_PARAMETERS)
{
    accelerate_realtape_loaders.v ^=1;

}
*/

void menu_realtape_loading_sound(MENU_ITEM_PARAMETERS)
{
    realtape_loading_sound.v ^=1;
}

void menu_msx_loading_noise_reduction(MENU_ITEM_PARAMETERS)
{
    msx_loading_noise_reduction.v ^=1;
}

void menu_tape_tzx_suppress_pause(MENU_ITEM_PARAMETERS)
{
    tzx_suppress_pause.v ^=1;
}

void menu_realtape_algorithm_new(MENU_ITEM_PARAMETERS)
{
    realtape_algorithm_new.v ^=1;
}

void menu_realtape_algorithm_new_noise_reduction(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced("Noise reduction",&realtape_algorithm_new_noise_reduction,4,+1,0,127,0);
}


void menu_tape_zx8081_disable_tape_traps(MENU_ITEM_PARAMETERS)
{
    zx8081_disable_tape_traps.v ^=1;
}



void menu_realtape_wave_offset(MENU_ITEM_PARAMETERS)
{
        int valor_offset;

        char string_offset[5];


        sprintf (string_offset,"%d",realtape_wave_offset);

        menu_ventana_scanf("Offset",string_offset,5);

        valor_offset=parse_string_to_number(string_offset);

    if (valor_offset<-128 || valor_offset>127) {
        debug_printf (VERBOSE_ERR,"Invalid offset");
        return;
    }

    realtape_wave_offset=valor_offset;

}

void menu_tape_autorewind(MENU_ITEM_PARAMETERS)
{
    tape_auto_rewind.v ^=1;
}



//menu settings tape
void menu_settings_tape(MENU_ITEM_PARAMETERS)
{
        menu_item *array_menu_settings_tape;
    menu_item item_seleccionado;
    int retorno_menu;

        do {
                //char string_tape_load_shown[20],string_tape_load_inserted[50],string_tape_save_shown[20],string_tape_save_inserted[50];
        //char string_realtape_shown[23];

        menu_add_item_menu_en_es_ca_inicial(&array_menu_settings_tape,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Standard Tape ---","--- Cinta Estándar ---","--- Cinta Estàndard ---");


        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_standard_to_real_tape_fallback,NULL,
            "Fa~~llback to real tape","Fa~~llback a cinta real","Fa~~llback a cinta real");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ",(standard_to_real_tape_fallback.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_settings_tape,'l');
        menu_add_item_menu_tooltip(array_menu_settings_tape,"If this standard tape is detected as real tape, reinsert tape as real tape");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"While loading the standard tape, if a custom loading routine is detected, "
                    "the tape will be ejected from standard tape and inserted it as real tape. If autoload tape is enabled, "
                    "the machine will be resetted and loaded the tape from the beginning");


        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_any_flag,NULL,
            "~~Any flag loading","Carga cu~~alquier flag","Carregar qu~~alsevol flag");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (tape_any_flag_loading.v==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_tape,'a');
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Enables tape load routine to load without knowing block flag");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Enables tape load routine to load without knowing block flag. You must enable it on Tape Copy programs and also on Rocman game");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);




        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_simulate_real_load,NULL,
            "~~Simulate real load","~~Simular carga real","~~Simular càrrega real");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (tape_loading_simulate.v==1 ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_tape,'s');
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Simulate sound and loading stripes");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Simulate sound and loading stripes. You can skip simulation pressing any key (and the data is loaded)");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);

        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_simulate_real_load_fast,menu_tape_simulate_real_load_cond,
            "Fast Simulate real load","Carga real simulada rápida","Càrrega real simulada ràpida");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (tape_loading_simulate_fast.v==1 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Simulate sound and loading stripes at faster speed");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Simulate sound and loading stripes at faster speed");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);

        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_tzx_suppress_pause,NULL,
            "TZX delete pause","TZX eliminar pausa","TZX eliminar pausa");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (tzx_suppress_pause.v==1 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Do not follow pauses on TZX tapes");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Do not follow pauses on TZX tapes");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);

        if (MACHINE_IS_ZX8081) {
            menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_zx8081_disable_tape_traps,NULL,
                "Tape traps","Traps de cinta","Traps de cinta");
            menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (zx8081_disable_tape_traps.v==1 ? ' ' : 'X'));
            menu_add_item_menu_tooltip(array_menu_settings_tape,"Enable tape traps on ZX80/81");
            menu_add_item_menu_ayuda(array_menu_settings_tape,"Enable tape traps on ZX80/81");
        }



        menu_add_item_menu_separator(array_menu_settings_tape);


        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_SEPARADOR,NULL,NULL,
            "--- Input Real Tape ---","--- Cinta Real de Entrada ---","--- Cinta Real d'Entrada ---");

        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_loading_sound,NULL,
            "Loading sound","Sonido de carga","So de càrrega");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (realtape_loading_sound.v==1 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Enable loading sound");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Enable loading sound. With sound disabled, the tape is also loaded");

        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_algorithm_new,NULL,
            "Alternative algorithm","Algoritmo alternativo","Algoritme alternatiu");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (realtape_algorithm_new.v==1 ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Use alternative loading algorithm");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Use alternative loading algorithm. Gives better results with non-zero centered audio tapes but without noise");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);

        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,NULL,NULL,
            "Invert signal","Invertir señal","Invertir senyal");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (realtape_last_value_invert_signal.v ? 'X' : ' '));
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Invert signal, useful for some ZX81 tapes for example");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Invert signal, useful for some ZX81 tapes for example");
        menu_add_item_menu_opcion_conmuta(array_menu_settings_tape,&realtape_last_value_invert_signal);
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);

        if (realtape_algorithm_new.v) {
            menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_algorithm_new_noise_reduction,NULL,
                "Noise reduction","Reducción de ruido","Reducció de soroll");
            menu_add_item_menu_sufijo_format(array_menu_settings_tape," [%d]",realtape_algorithm_new_noise_reduction);
            menu_add_item_menu_prefijo_format(array_menu_settings_tape,"    ");
            menu_add_item_menu_tooltip(array_menu_settings_tape,"Noise reduction value");
            menu_add_item_menu_ayuda(array_menu_settings_tape,"Noise reduction value. Set a value >0 when you need to reduce noise");
            menu_add_item_menu_es_avanzado(array_menu_settings_tape);
        }


        else {

            menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_volumen,NULL,
                "Volume bit 1 range","Rango Volumen bit 1","Rang Volum bit 1");
            menu_add_item_menu_sufijo_format(array_menu_settings_tape," [%s%d]",(realtape_volumen>0 ? "+" : ""),realtape_volumen);
            menu_add_item_menu_prefijo_format(array_menu_settings_tape,"    ");
            menu_add_item_menu_tooltip(array_menu_settings_tape,"Volume bit 1 starting range value");
            menu_add_item_menu_ayuda(array_menu_settings_tape,"The input audio value read (considering range from -128 to +127) is treated "
                        "normally as 1 if the value is in range 0...+127, and 0 if it is in range -127...-1. This setting "
                        "increases this 0 (of range 0...+127) to consider it is a bit 1. I have found this value is better to be 0 "
                        "on Spectrum, and 2 on ZX80/81");
            menu_add_item_menu_es_avanzado(array_menu_settings_tape);
        }



        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_wave_offset,NULL,
            "Level Offset","Desplazamiento nivel","Desplaçament nivell");
        menu_add_item_menu_sufijo_format(array_menu_settings_tape," [%d]",realtape_wave_offset);
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"    ");
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Apply offset to sound value read");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Indicates some value (positive or negative) to sum to the raw value read "
                    "(considering range from -128 to +127) to the input audio value read");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);


        if (MACHINE_IS_MSX) {
            menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_msx_loading_noise_reduction,NULL,
                "MSX Loading noise reduction","Reducción ruido carga MSX","Reducció soroll càrrega MSX");
            menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ",(msx_loading_noise_reduction.v==1 ? 'X' : ' '));
            menu_add_item_menu_es_avanzado(array_menu_settings_tape);
        }

        /*
        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_realtape_accelerate_realtape_loaders,NULL,
                "A~~ccelerate loaders","A~~celerar cargadores","A~~ccelerar carregadors");
            menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ",(accelerate_realtape_loaders.v==1 ? 'X' : ' '));
            menu_add_item_menu_shortcut(array_menu_settings_tape,'c');
            menu_add_item_menu_tooltip(array_menu_settings_tape,"Set top speed setting when loading a real tape");
            menu_add_item_menu_ayuda(array_menu_settings_tape,"Set top speed setting when loading a real tape");
            menu_add_item_menu_es_avanzado(array_menu_settings_tape);
        }
        */


        menu_add_item_menu_separator(array_menu_settings_tape);
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);


        menu_add_item_menu_en_es_ca(array_menu_settings_tape,MENU_OPCION_NORMAL,menu_tape_autorewind,NULL,
            "Autorew~~ind","Autorebob~~inar","Autorebob~~inar");
        menu_add_item_menu_prefijo_format(array_menu_settings_tape,"[%c] ", (tape_auto_rewind.v ? 'X' : ' '));
        menu_add_item_menu_shortcut(array_menu_settings_tape,'i');
        menu_add_item_menu_tooltip(array_menu_settings_tape,"Autorewind tape when reaching end of tape");
        menu_add_item_menu_ayuda(array_menu_settings_tape,"Autorewind tape when reaching end of tape");
        menu_add_item_menu_es_avanzado(array_menu_settings_tape);




        menu_add_item_menu_separator(array_menu_settings_tape);


        menu_add_ESC_item(array_menu_settings_tape);

        retorno_menu=menu_dibuja_menu_no_title_lang(&settings_tape_opcion_seleccionada,&item_seleccionado,array_menu_settings_tape,"Tape Settings" );



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
                    if (item_seleccionado.menu_funcion!=NULL) {
                            //printf ("actuamos por funcion\n");
                            item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                    }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);


}






zxvision_window menu_zxdesktop_set_userdef_button_func_action_ventana;



//Para hacer un preview del boton
void menu_zxdesktop_set_userdef_button_func_action_putpixel(z80_int *destino GCC_UNUSED,int x,int y,int ancho GCC_UNUSED,int alto GCC_UNUSED,int color)
{
    //scr_putpixel(x,y,color);
    //zxvision_window *ventana;
    //ventana=&menu_zxdesktop_set_userdef_button_func_action_ventana;


    zxvision_putpixel(&menu_zxdesktop_set_userdef_button_func_action_ventana,x,y,color);
}


#define ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_ANCHO_VENTANA 29
#define ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_ALTO_VENTANA 20

//Ubicar el boton hacia la derecha de la ventana
#define ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_OFFSET_BUTTON (ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_ANCHO_VENTANA-(ZESARUX_ASCII_LOGO_ANCHO/menu_char_width)-2)



void menu_zxdesktop_set_userdef_button_func_action_overlay(void)
{


    zxvision_window *ventana;
    ventana=&menu_zxdesktop_set_userdef_button_func_action_ventana;




    menu_speech_set_tecla_pulsada(); //Si no, envia continuamente todo ese texto a speech

    //si ventana minimizada, no ejecutar todo el codigo de overlay
    if (ventana->is_minimized) return;


    char **puntero_bitmap;

    int numero_boton=userdef_button_func_action_opcion_seleccionada;

    //Que el número del botón esté dentro del rango total y ademas evitamos el 0 (default)
    if (numero_boton>0 && numero_boton<MAX_F_FUNCTIONS) {
        puntero_bitmap=defined_direct_functions_array[numero_boton].bitmap_button;
        puntero_bitmap=alter_zesarux_ascii_logo(puntero_bitmap);

        int offset_x=ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_OFFSET_BUTTON*menu_char_width;
        int offset_y=ventana->offset_y;

        //Desplazar putpixel segun el offset de scroll
        offset_y *=menu_char_height;

        //Primero poner todo el fondo del botón en color blanco
        int x,y;

        for (x=0;x<ZESARUX_ASCII_LOGO_ANCHO;x++) {
            for (y=0;y<ZESARUX_ASCII_LOGO_ALTO;y++) {
                zxvision_putpixel(ventana,offset_x+x,offset_y+y,7);
            }
        }

        //Y dibujar dicho botón
        int nivel_zoom=1;
        screen_put_asciibitmap_generic(puntero_bitmap,NULL,offset_x,offset_y,ZESARUX_ASCII_LOGO_ANCHO,ZESARUX_ASCII_LOGO_ALTO,
            0,0,menu_zxdesktop_set_userdef_button_func_action_putpixel,nivel_zoom,0,1);
    }

    //Siempre hará el dibujado de contenido para evitar que cuando esta en background, otra ventana por debajo escriba algo,
    //y entonces como esta no redibuja siempre, al no escribir encima, se sobreescribe este contenido con el de otra ventana
    //En ventanas que no escriben siempre su contenido, siempre deberia estar zxvision_draw_window_contents que lo haga siempre
    zxvision_draw_window_contents(ventana);
}


//Seleccionar accion para un boton o para una tecla F, funcion comun a las dos
//Retorna indice a accion
int menu_zxdesktop_set_userdef_button_func_action(int accion_inicial_seleccionada)
{

    int alto_ventana=ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_ALTO_VENTANA;
    int ancho_ventana=ZXDESKTOP_DEFINE_CUSTOM_BUTTONS_ANCHO_VENTANA;

    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;


    //En este caso creamos un menu tabulado porque necesitamos crear nosotros la ventana antes para
    //poderla hacer mas ancha para ubicar el dibujo del boton seleccionado
    zxvision_window *ventana;

    ventana=&menu_zxdesktop_set_userdef_button_func_action_ventana;

    zxvision_new_window(ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,MAX_F_FUNCTIONS+2,"Set Action");

    //Decir que siempre hay que borrar cache al refrescar, especial en el caso de accion por defecto y que no tiene dibujo
    ventana->must_clear_cache_on_draw=1;
    zxvision_draw_window(ventana);


    //userdef_button_func_action_opcion_seleccionada=defined_buttons_functions_array[valor_opcion];
    userdef_button_func_action_opcion_seleccionada=accion_inicial_seleccionada;


    //cambio overlay
    zxvision_set_window_overlay(ventana,menu_zxdesktop_set_userdef_button_func_action_overlay);

    menu_item *array_menu_zxdesktop_set_userdef_button_func_action;
    menu_item item_seleccionado;
    int retorno_menu;


    char buffer_texto[40];

    int i;
    for (i=0;i<MAX_F_FUNCTIONS;i++) {

        //enum defined_f_function_ids accion=defined_buttons_functions_array[i];

        sprintf (buffer_texto,"%s",defined_direct_functions_array[i].texto_funcion);


        if (i==0) menu_add_item_menu_inicial_format(&array_menu_zxdesktop_set_userdef_button_func_action,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        else menu_add_item_menu_format(array_menu_zxdesktop_set_userdef_button_func_action,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

        menu_add_item_menu_tabulado(array_menu_zxdesktop_set_userdef_button_func_action,1,i);
        menu_add_item_menu_tooltip(array_menu_zxdesktop_set_userdef_button_func_action,defined_direct_functions_array[i].texto_tooltip);

    }


    //menu_add_item_menu_separator(array_menu_zxdesktop_set_userdef_button_func_action);
    menu_add_ESC_item(array_menu_zxdesktop_set_userdef_button_func_action);
    menu_add_item_menu_tabulado(array_menu_zxdesktop_set_userdef_button_func_action,1,i+1);

    retorno_menu=menu_dibuja_menu_no_title_lang(&userdef_button_func_action_opcion_seleccionada,&item_seleccionado,array_menu_zxdesktop_set_userdef_button_func_action,"Set Action" );

    //restauramos modo normal de texto de menu


    //En caso de menus tabulados, suele ser necesario esto. Si no, la ventana se quedaria visible


    //Asumimos que se pulsa ESC
    int indice_retorno=-1;


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
        //Si se pulsa Enter
        indice_retorno=userdef_button_func_action_opcion_seleccionada;
        //defined_buttons_functions_array[valor_opcion]=indice;
    }


    //En caso de menus tabulados, es responsabilidad de este de liberar ventana
    zxvision_destroy_window(ventana);

    return indice_retorno;

}


#define ZXDESKTOP_GET_WINDOW_ANCHO_VENTANA 23
#define ZXDESKTOP_GET_WINDOW_ALTO_VENTANA 20

//Ubicar el boton hacia la derecha de la ventana
#define ZXDESKTOP_GET_WINDOW_OFFSET_BUTTON (ZXDESKTOP_GET_WINDOW_ANCHO_VENTANA-(ZESARUX_ASCII_LOGO_ANCHO/menu_char_width)-2)




zxvision_window menu_zxdesktop_get_window_list_ventana;

int menu_zxdesktop_get_window_list_opcion_seleccionada=0;

//Para hacer un preview del boton
void menu_zxdesktop_get_window_list_putpixel(z80_int *destino GCC_UNUSED,int x,int y,int ancho GCC_UNUSED,int alto GCC_UNUSED,int color)
{
    //scr_putpixel(x,y,color);
    //zxvision_window *ventana;
    //ventana=&menu_zxdesktop_set_userdef_button_func_action_ventana;


    zxvision_putpixel(&menu_zxdesktop_get_window_list_ventana,x,y,color);
}

void menu_zxdesktop_get_window_list_overlay(void)
{


    zxvision_window *ventana;
    ventana=&menu_zxdesktop_get_window_list_ventana;




    menu_speech_set_tecla_pulsada(); //Si no, envia continuamente todo ese texto a speech

    //si ventana minimizada, no ejecutar todo el codigo de overlay
    if (ventana->is_minimized) return;


    char **puntero_bitmap;

    int numero_boton=menu_zxdesktop_get_window_list_opcion_seleccionada;

    //printf("numero boton: %d %s %p\n",
      //  numero_boton,zxvision_known_window_names_array[numero_boton].nombre,zxvision_known_window_names_array[numero_boton].start);

    //Que el número del botón esté dentro del rango total, por si acaso
    int i;
    int salir=0;

    for (i=0;i<=numero_boton && !salir;i++) {
        //printf("%d %p\n",i,zxvision_known_window_names_array[i].start);
        if (zxvision_known_window_names_array[i].start==NULL) {
            //printf("indice %d invalido\n",numero_boton);
            salir=1;
        }
    }

    if (!salir) {

        puntero_bitmap=zxvision_known_window_names_array[numero_boton].bitmap_button;

        int offset_x=ZXDESKTOP_GET_WINDOW_OFFSET_BUTTON*menu_char_width;
        int offset_y=ventana->offset_y;

        //Desplazar putpixel segun el offset de scroll
        offset_y *=menu_char_height;

        //Primero poner todo el fondo del botón en color blanco
        int x,y;

        for (x=0;x<ZESARUX_ASCII_LOGO_ANCHO;x++) {
            for (y=0;y<ZESARUX_ASCII_LOGO_ALTO;y++) {
                zxvision_putpixel(ventana,offset_x+x,offset_y+y,7);
            }
        }

        //Y dibujar dicho botón
        int nivel_zoom=1;
        screen_put_asciibitmap_generic(puntero_bitmap,NULL,offset_x,offset_y,ZESARUX_ASCII_LOGO_ANCHO,ZESARUX_ASCII_LOGO_ALTO,
            0,0,menu_zxdesktop_get_window_list_putpixel,nivel_zoom,0,1);

    }


    //Siempre hará el dibujado de contenido para evitar que cuando esta en background, otra ventana por debajo escriba algo,
    //y entonces como esta no redibuja siempre, al no escribir encima, se sobreescribe este contenido con el de otra ventana
    //En ventanas que no escriben siempre su contenido, siempre deberia estar zxvision_draw_window_contents que lo haga siempre
    zxvision_draw_window_contents(ventana);
}


//Ventana con lista de ventanas posibles
int menu_zxdesktop_get_window_list(void)
{

    int alto_ventana=ZXDESKTOP_GET_WINDOW_ALTO_VENTANA;
    int ancho_ventana=ZXDESKTOP_GET_WINDOW_ANCHO_VENTANA;

    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;


    //En este caso creamos un menu tabulado porque necesitamos crear nosotros la ventana antes para
    //poderla hacer mas ancha para ubicar el dibujo del boton seleccionado
    zxvision_window *ventana;

    ventana=&menu_zxdesktop_get_window_list_ventana;

    //Maximo de listado de 100 ventanas
    zxvision_new_window(ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,100,"Select Window");

    //Decir que siempre hay que borrar cache al refrescar, especial en el caso de accion por defecto y que no tiene dibujo
    ventana->must_clear_cache_on_draw=1;
    zxvision_draw_window(ventana);


    //cambio overlay
    zxvision_set_window_overlay(ventana,menu_zxdesktop_get_window_list_overlay);

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;


    char buffer_texto[40];

    menu_zxdesktop_get_window_list_opcion_seleccionada=0;

    int i=0;
    int salir=0;
    while (!salir) {

        if (zxvision_known_window_names_array[i].start==NULL) salir=1;
        else {

            //enum defined_f_function_ids accion=defined_buttons_functions_array[i];

            sprintf (buffer_texto,"%s",zxvision_known_window_names_array[i].nombre_corto);


            if (i==0) menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
            else menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

            menu_add_item_menu_tabulado(array_menu_common,1,i);

            i++;
        }

    }

    //Reasignar total alto al total de ventanas real, y para que quepa opcion ESC
    int total_alto=i+2;
    zxvision_set_total_height(ventana,total_alto);


    menu_add_ESC_item(array_menu_common);
    menu_add_item_menu_tabulado(array_menu_common,1,i+1);

    retorno_menu=menu_dibuja_menu_no_title_lang(&menu_zxdesktop_get_window_list_opcion_seleccionada,&item_seleccionado,array_menu_common,"Select Window" );

    //restauramos modo normal de texto de menu


    //En caso de menus tabulados, suele ser necesario esto. Si no, la ventana se quedaria visible


    //Asumimos que se pulsa ESC
    int indice_retorno=-1;


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
        //Si se pulsa Enter
        indice_retorno=menu_zxdesktop_get_window_list_opcion_seleccionada;
    }


    //En caso de menus tabulados, es responsabilidad de este de liberar ventana
    zxvision_destroy_window(ventana);

    return indice_retorno;

}

//Función auxiliar para asignar parametros adicionales a iconos, botones a acciones, o f funciones,
//Dependiendo del tipo de accion, si es por ejemplo  OPEN_WINDOW, pedir al usuario de la lista de ventanas y ademas asignar el nombre del icono como el nombre_corto de la ventana
//nombre_icono vale NULL si no aplica a ese elemento (o sea ni para botones ni para f-funciones)
//Parecido a zxvision_add_extra_parameters_element_action pero aqui se pueden pedir cosas al usuario, como la ventana a elegir
void zxdesktop_add_extra_parameters_element_action(enum defined_f_function_ids accion, char *parametros, char *nombre_icono)
{

    //Si es open window, mostrar lista de posibles ventanas
    if (accion==F_FUNCION_OPEN_WINDOW) {
        int elemento=menu_zxdesktop_get_window_list();
        if (elemento>=0) {

            if (zxvision_known_window_is_valid_by_index(elemento)>=0) {
                strcpy(parametros,
                    zxvision_known_window_names_array[elemento].nombre);


                if (nombre_icono!=NULL) {
                    //Asignar nombre para icono
                    strcpy(nombre_icono,
                        zxvision_known_window_names_array[elemento].nombre_corto);
                }
            }


        }
    }

    else zxvision_add_extra_parameters_element_action(accion, parametros, nombre_icono);

}


//Definir boton de DAVID desktop a accion
void menu_zxdesktop_set_userdef_buttons_functions(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_zxdesktop_set_userdef_buttons_functions;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial(&array_menu_zxdesktop_set_userdef_buttons_functions,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        char buffer_texto[40];

        int i;
        for (i=0;i<MAX_USERDEF_BUTTONS;i++) {

            int indice_tabla=defined_buttons_functions_array[i];

            //tabulado todo a misma columna, agregamos un espacio con F entre 1 y 9
            sprintf (buffer_texto,"Button %d %s[%s]",i+1,(i+1<=9 ? " " : ""),defined_direct_functions_array[indice_tabla].texto_funcion);


            //if (i==0) menu_add_item_menu_inicial_format(&array_menu_zxdesktop_set_userdef_buttons_functions,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
            menu_add_item_menu_format(array_menu_zxdesktop_set_userdef_buttons_functions,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

            menu_add_item_menu_valor_opcion(array_menu_zxdesktop_set_userdef_buttons_functions,i);



            //Algunas acciones que permiten extra info
            if (
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_OPEN_WINDOW ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_SEND_KEYS_MENU ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_SET_MACHINE ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_SNAPSHOT ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_TAPE ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_GENERIC_SMARTLOAD
            ) {
                char string_extra_info[16];
                menu_tape_settings_trunc_name(defined_buttons_functions_array_parameters[i],string_extra_info,16);

                menu_add_item_menu_en_es_ca(array_menu_zxdesktop_set_userdef_buttons_functions,MENU_OPCION_NORMAL,NULL,NULL,
                    " Parameters"," Parámetros"," Paràmetres");
                menu_add_item_menu_sufijo_format(array_menu_zxdesktop_set_userdef_buttons_functions,": %s",string_extra_info);
                menu_add_item_menu_tooltip(array_menu_zxdesktop_set_userdef_buttons_functions,"Parameters for some actions, like window name for OpenWindow action");
                menu_add_item_menu_ayuda(array_menu_zxdesktop_set_userdef_buttons_functions,"Parameters for some actions, like window name for OpenWindow action");

                //Esto es un poco chapuza... para indicar que es Parameters, la opcion tiene bit 8 alzado
                menu_add_item_menu_valor_opcion(array_menu_zxdesktop_set_userdef_buttons_functions,i | 256);
            }




        }



        menu_add_item_menu_separator(array_menu_zxdesktop_set_userdef_buttons_functions);

        menu_add_ESC_item(array_menu_zxdesktop_set_userdef_buttons_functions);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&zxdesktop_set_userdef_buttons_functions_opcion_seleccionada,&item_seleccionado,array_menu_zxdesktop_set_userdef_buttons_functions,"Set Buttons" );




        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion. Se llama a la funcion de elegir accion siempre

            //Se llama a la funcion de elegir accion o establecer extra info
            if (item_seleccionado.valor_opcion>=256) {
                //Establecer extra info
                //char defined_f_functions_keys_array_parameters[MAX_F_FUNCTIONS_KEYS][PATH_MAX]={

                int indice=item_seleccionado.valor_opcion & 0xFF;

                menu_ventana_scanf("Parameters",defined_buttons_functions_array_parameters[indice],PATH_MAX);

            }

            else {

                //printf ("actuamos por funcion\n");

                int accion_seleccionada=defined_buttons_functions_array[item_seleccionado.valor_opcion];

                int indice_retorno=menu_zxdesktop_set_userdef_button_func_action(accion_seleccionada);

                if (indice_retorno>=0) {
                    //printf("definimos boton. boton %d accion %d\n",item_seleccionado.valor_opcion,indice_retorno);
                    defined_buttons_functions_array[item_seleccionado.valor_opcion]=indice_retorno;

                    //Asignar parametros extra segun el tipo de accion
                    enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(indice_retorno);

                    zxdesktop_add_extra_parameters_element_action(accion,
                        defined_buttons_functions_array_parameters[item_seleccionado.valor_opcion],NULL);


                }

            }


        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

    //cerrar menu precedente. Esto se comporta como una ventana y no como un menu
    //salir_todos_menus=1;
}



void menu_hardware_set_f_functions(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_hardware_set_f_functions;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        menu_add_item_menu_inicial(&array_menu_hardware_set_f_functions,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        //char buffer_texto[40];

        int i;
        for (i=0;i<MAX_F_FUNCTIONS_KEYS;i++) {

            int indice_tabla=defined_f_functions_keys_array[i];

            //tabulado todo a misma columna, agregamos un espacio con F entre 1 y 9
            //sprintf (buffer_texto,"Key F%d %s[%s]",i+1,(i+1<=9 ? " " : ""),defined_direct_functions_array[indice_tabla].texto_funcion);

            //menu_add_item_menu_format(array_menu_hardware_set_f_functions,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

            menu_add_item_menu_en_es_ca(array_menu_hardware_set_f_functions,MENU_OPCION_NORMAL,NULL,NULL,
                "Key F","Tecla F","Tecla F");

            //tabulado todo a misma columna, agregamos un espacio con F entre 1 y 9
            menu_add_item_menu_sufijo_format(array_menu_hardware_set_f_functions,
                "%d %s[%s]",i+1,(i+1<=9 ? " " : ""),defined_direct_functions_array[indice_tabla].texto_funcion);

            menu_add_item_menu_valor_opcion(array_menu_hardware_set_f_functions,i);

            //Algunas acciones que permiten extra info
            if (
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_OPEN_WINDOW ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_SEND_KEYS_MENU ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_SET_MACHINE ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_SNAPSHOT ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_TAPE ||
                defined_direct_functions_array[indice_tabla].id_funcion==F_FUNCION_DESKTOP_GENERIC_SMARTLOAD
            ) {
                char string_extra_info[16];
                menu_tape_settings_trunc_name(defined_f_functions_keys_array_parameters[i],string_extra_info,16);

                menu_add_item_menu_en_es_ca(array_menu_hardware_set_f_functions,MENU_OPCION_NORMAL,NULL,NULL,
                    " Parameters"," Parámetros"," Paràmetres");
                menu_add_item_menu_sufijo_format(array_menu_hardware_set_f_functions,": %s",string_extra_info);
                menu_add_item_menu_tooltip(array_menu_hardware_set_f_functions,"Parameters for some actions, like window name for OpenWindow action");
                menu_add_item_menu_ayuda(array_menu_hardware_set_f_functions,"Parameters for some actions, like window name for OpenWindow action");

                //Esto es un poco chapuza... para indicar que es Parameters, la opcion tiene bit 8 alzado
                menu_add_item_menu_valor_opcion(array_menu_hardware_set_f_functions,i | 256);
            }
        }



        menu_add_item_menu_separator(array_menu_hardware_set_f_functions);

        menu_add_ESC_item(array_menu_hardware_set_f_functions);

        retorno_menu=menu_dibuja_menu(&hardware_set_f_functions_opcion_seleccionada,&item_seleccionado,array_menu_hardware_set_f_functions,
            "Set Function keys","Define Teclas de funciones","Defineix Tecles de funcions");


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //Se llama a la funcion de elegir accion o establecer extra info
            if (item_seleccionado.valor_opcion>=256) {
                //Establecer extra info
                //char defined_f_functions_keys_array_parameters[MAX_F_FUNCTIONS_KEYS][PATH_MAX]={

                int indice=item_seleccionado.valor_opcion & 0xFF;

                menu_ventana_scanf("Parameters",defined_f_functions_keys_array_parameters[indice],PATH_MAX);

            }

            else {

                //printf ("actuamos por funcion\n");

                int accion_seleccionada=defined_f_functions_keys_array[item_seleccionado.valor_opcion];

                //hardware_set_f_func_action_opcion_seleccionada=defined_f_functions_keys_array[valor_opcion];

                int indice_retorno=menu_zxdesktop_set_userdef_button_func_action(accion_seleccionada);

                if (indice_retorno>=0) {
                    //printf("definimos fkey. tecla f %d accion %d\n",item_seleccionado.valor_opcion,indice_retorno);
                    defined_f_functions_keys_array[item_seleccionado.valor_opcion]=indice_retorno;

                    //Asignar parametros extra segun el tipo de accion
                    enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(indice_retorno);

                    zxdesktop_add_extra_parameters_element_action(accion,
                        defined_f_functions_keys_array_parameters[item_seleccionado.valor_opcion], NULL);

                }
            }

        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);
}




void menu_ext_desk_settings_enable(MENU_ITEM_PARAMETERS)
{

    debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;

    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);



    screen_ext_desktop_enabled ^=1;



    screen_init_pantalla_and_others_and_realjoystick();


    debug_printf(VERBOSE_INFO,"Creating Screen");

    menu_init_footer();

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);


    //Cerrar ventamas y olvidar geometria ventanas, cuando quitamos DAVID desktop
    if (!screen_ext_desktop_enabled) {
        zxvision_window_delete_all_windows_and_clear_geometry();
    }

    if (screen_ext_desktop_enabled) {
        //Reordenar iconos por si habia alguno antes
        //zxvision_reorder_configurable_icons();

        //Comprobar posiciones iconos y reajustar
        zxvision_check_all_configurable_icons_positions(0);

        //Crear iconos por defecto si hace falta
        create_default_zxdesktop_configurable_icons();
    }

    zxvision_reorder_configurable_icons_if_auto();

    //Cambiar nombres cortos/largos de menus en topbar segun si DAVID desktop activado o no
    topbar_guess_show_short_menu_names_variable();

    cls_menu_overlay();


}

void menu_ext_desk_settings_custom_width_height(int reorganize_windows)
{

    debug_printf(VERBOSE_INFO,"End Screen");

    //Guardar funcion de texto overlay activo, para desactivarlo temporalmente. No queremos que se salte a realloc_layers simultaneamente,
    //mientras se hace putpixel desde otro sitio -> provocaria escribir pixel en layer que se esta reasignando
  void (*previous_function)(void);
  int menu_antes;

    screen_end_pantalla_save_overlay(&previous_function,&menu_antes);


    screen_init_pantalla_and_others_and_realjoystick();

    debug_printf(VERBOSE_INFO,"Creating Screen");

    menu_init_footer();

    screen_restart_pantalla_restore_overlay(previous_function,menu_antes);

    //Cerrar ventamas y olvidar geometria ventanas
    //zxvision_window_delete_all_windows_and_clear_geometry();

    //Reorganizar ventanas solo si conviene (cuando tamaño pasa a ser menor)
    if (reorganize_windows)	{
        zxvision_rearrange_background_windows(0,1);

        //Comprobar posiciones iconos y reajustar
        zxvision_check_all_configurable_icons_positions(0);
    }

    zxvision_reorder_configurable_icons_if_auto();

    //Conveniente esto para borrar "restos" de ventanas
    cls_menu_overlay();


}



void menu_ext_desk_settings_custom_width(MENU_ITEM_PARAMETERS)
{

    int reorganize_windows=0;

    char string_width[5];

    sprintf (string_width,"%d",zxdesktop_width);


    menu_ventana_scanf("Width",string_width,5);

    int valor=parse_string_to_number(string_width);

    if (valor<0 || valor>ZXDESKTOP_MAX_WIDTH_MENU_LIMIT) {
        debug_printf (VERBOSE_ERR,"Invalid value");
        return;
    }


    if (valor<zxdesktop_width) reorganize_windows=1;

    zxdesktop_width=valor;


    menu_ext_desk_settings_custom_width_height(reorganize_windows);


}


void menu_ext_desk_settings_custom_height(MENU_ITEM_PARAMETERS)
{

    int reorganize_windows=0;

    char string_height[5];

    sprintf (string_height,"%d",zxdesktop_height);


    menu_ventana_scanf("Height",string_height,5);

    int valor=parse_string_to_number(string_height);

    if (valor<0 || valor>ZXDESKTOP_MAX_HEIGHT_MENU_LIMIT) {
        debug_printf (VERBOSE_ERR,"Invalid value");
        return;
    }

    //Valor tiene que ser multiple de 8, si no, el footer no se ve bien
    valor &=(65535-7);


    if (valor<zxdesktop_height) reorganize_windows=1;

    zxdesktop_height=valor;


    menu_ext_desk_settings_custom_width_height(reorganize_windows);


}

void menu_ext_desk_settings_width(MENU_ITEM_PARAMETERS)
{

    menu_ext_desk_settings_width_enlarge_reduce(1);
}

void menu_ext_desk_settings_height(MENU_ITEM_PARAMETERS)
{

    menu_ext_desk_settings_height_enlarge_reduce(1);
}

void menu_ext_desk_settings_filltype(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_fill++;
    if (menu_ext_desktop_fill>MENU_MAX_EXT_DESKTOP_FILL_NUMBER) menu_ext_desktop_fill=0;
}

void menu_ext_desk_settings_fillcolor(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_fill_first_color++;
    if (menu_ext_desktop_fill_first_color==16) menu_ext_desktop_fill_first_color=0;
}

void menu_ext_desk_settings_fillcolor_second(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_fill_second_color++;
    if (menu_ext_desktop_fill_second_color==16) menu_ext_desktop_fill_second_color=0;
}

/*
int menu_ext_desktop_fill=1;
int menu_ext_desktop_fill_first_color=1;
*/

void menu_ext_desk_settings_placemenu(MENU_ITEM_PARAMETERS)
{
    screen_ext_desktop_place_menu ^=1;
}

void menu_ext_desk_settings_direct_upper_buttons(MENU_ITEM_PARAMETERS)
{
    menu_zxdesktop_upper_buttons_enabled.v ^=1;
    zxvision_reorder_configurable_icons_if_auto();
}

void menu_ext_desk_settings_direct_lower_buttons(MENU_ITEM_PARAMETERS)
{
    menu_zxdesktop_lower_buttons_enabled.v ^=1;
}

void menu_ext_desk_settings_upper_transparent(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_transparent_upper_buttons.v ^=1;
}

void menu_ext_desk_settings_lower_transparent(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_transparent_lower_buttons.v ^=1;
}

void menu_ext_desk_settings_configurable_icons_transparent(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_transparent_configurable_icons.v ^=1;
}

void menu_ext_desk_settings_configurable_icons_text_background(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_configurable_icons_text_background.v ^=1;
}

void menu_ext_desk_settings_configurable_icons_short_text(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_configurable_icons_short_text.v ^=1;
}

void menu_ext_desk_settings_upper_box(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_disable_box_upper_buttons.v ^=1;
}

void menu_ext_desk_settings_lower_box(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_disable_box_lower_buttons.v ^=1;
}

int menu_ext_desktop_cond(void)
{
    if (ventana_fullscreen) return 0;
    return 1;
}

void menu_ext_desk_settings_switch_button(MENU_ITEM_PARAMETERS)
{
    zxdesktop_switch_button_enabled.v ^=1;
}

void menu_zxdesktop_scrfile(MENU_ITEM_PARAMETERS)
{
    char *filtros[17];

    filtros[0]="scr";
    filtros[1]="tap";
    filtros[2]="tzx";
    filtros[3]="pzx";
    filtros[4]="trd";
    filtros[5]="ddh";
    filtros[6]="dsk";
    filtros[7]="zsf";
    filtros[8]="sna";
    filtros[9]="sp";
    filtros[10]="z80";
    filtros[11]="p";
    filtros[12]="81";
    filtros[13]="mdr";
    filtros[14]="rmd";
    filtros[15]="rzx";
    filtros[16]=0;


    //guardamos directorio actual
    char directorio_actual[PATH_MAX];
    getcwd(directorio_actual,PATH_MAX);

    //Obtenemos directorio de cinta
    //si no hay directorio, vamos a rutas predefinidas
    if (zxdesktop_draw_scrfile_name[0]==0) menu_chdir_sharedfiles();

    else {
        char directorio[PATH_MAX];
        util_get_dir(zxdesktop_draw_scrfile_name,directorio);
        //printf ("strlen directorio: %d directorio: %s\n",strlen(directorio),directorio);

        //cambiamos a ese directorio, siempre que no sea nulo
        if (directorio[0]!=0) {
            debug_printf (VERBOSE_INFO,"Changing to last directory: %s",directorio);
            zvfs_chdir(directorio);
        }
    }



    //int ret;

    //ret=menu_filesel("Select file",filtros,zxdesktop_draw_scrfile_name);
    menu_filesel("Select file",filtros,zxdesktop_draw_scrfile_name);
    //volvemos a directorio inicial
    zvfs_chdir(directorio_actual);

    //Si esta activo, lo cargamos
    if (zxdesktop_draw_scrfile_enabled) zxdesktop_draw_scrfile_load();


}

void menu_zxdesktop_scrfile_enable(MENU_ITEM_PARAMETERS)
{
    zxdesktop_draw_scrfile_enabled ^=1;

    if (zxdesktop_draw_scrfile_enabled) zxdesktop_draw_scrfile_load();
}

void menu_zxdesktop_scrfile_centered(MENU_ITEM_PARAMETERS)
{
    zxdesktop_draw_scrfile_centered ^=1;
}

void menu_zxdesktop_scrfile_fillscale(MENU_ITEM_PARAMETERS)
{
    zxdesktop_draw_scrfile_fill_scale ^=1;
}

void menu_zxdesktop_scrfile_mix_background(MENU_ITEM_PARAMETERS)
{
    zxdesktop_draw_scrfile_mix_background ^=1;
}

void menu_zxdesktop_scrfile_scalefactor(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf_numero_enhanced_dynamic("Scale factor",&zxdesktop_draw_scrfile_scale_factor,3,+1,1,10,0);
}



void menu_zxdesktop_scrfile_disable_flash(MENU_ITEM_PARAMETERS)
{
    zxdesktop_draw_scrfile_disable_flash ^=1;

    zxdesktop_draw_scrfile_load();
}

void menu_ext_desk_settings_frame_emulated_display(MENU_ITEM_PARAMETERS)
{
    zxdesktop_disable_show_frame_around_display ^=1;
}

int menu_zxdesktop_add_configurable_icons(MENU_ITEM_PARAMETERS)
{
    int indice_retorno=menu_zxdesktop_set_userdef_button_func_action(0);

    int indice_icono=-1;

    if (indice_retorno>=0) {
        indice_icono=zxvision_add_configurable_icon(indice_retorno);


        if (indice_icono>=0) {
            //Asignar parametros extra segun el tipo de accion
            enum defined_f_function_ids accion=menu_da_accion_direct_functions_indice(indice_retorno);

            zxdesktop_add_extra_parameters_element_action(accion,
                zxdesktop_configurable_icons_list[indice_icono].extra_info,
                zxdesktop_configurable_icons_list[indice_icono].text_icon);

            zxdesktop_configurable_icons_clear_cache_bitmap(indice_icono);

        }
    }

    return indice_icono;
}

void menu_zxdesktop_add_configurable_icons_menu_item(MENU_ITEM_PARAMETERS)
{
    menu_zxdesktop_add_configurable_icons(valor_opcion);
}

void menu_zxdesktop_set_configurable_icons_choose(MENU_ITEM_PARAMETERS)
{
    //printf("cambiar tipo icono\n");
    int icono_seleccionado=valor_opcion;

    int indice_seleccionada=zxdesktop_configurable_icons_list[icono_seleccionado].indice_funcion;

    int indice_retorno=menu_zxdesktop_set_userdef_button_func_action(indice_seleccionada);

    if (indice_retorno>=0) {
        //printf("definimos boton. accion %d\n",indice_retorno);
        //int id_funcion=defined_direct_functions_array[accion_seleccionada].id_funcion;
        //Asignar funcion
        zxdesktop_configurable_icons_list[icono_seleccionado].indice_funcion=indice_retorno;

        //Asignar nombre accion, siempre que antes estuviera vacio. Si no, conservar texto anterior
        //Al crear iconos nuevos, el texto anterior está vacio, y se llama a esta función, es por eso que si el texto anterior
        //estaba vacío, sí se sobreescribe el nombre, para que los iconos nuevos tengan nombre
        if (zxdesktop_configurable_icons_list[icono_seleccionado].text_icon[0]==0) {
            strcpy(zxdesktop_configurable_icons_list[icono_seleccionado].text_icon,defined_direct_functions_array[indice_retorno].texto_funcion);
        }

        //Resetear parametros para no heredar parametros de accion anterior
        zxdesktop_configurable_icons_list[icono_seleccionado].extra_info[0]=0;

        zxdesktop_configurable_icons_list[icono_seleccionado].alternate_bitmap[0]=0;

        zxdesktop_configurable_icons_clear_cache_bitmap(icono_seleccionado);

        //Si ya existia, conservar posicion. Si no, poner una nueva
        if (zxdesktop_configurable_icons_list[icono_seleccionado].status==ZXDESKTOP_CUSTOM_ICON_NOT_EXISTS) {
            //printf("no existe\n");

            //Asignar posicion fija para icono
            //zxvision_set_configurable_icon_position(icono_seleccionado,430,110);

            //asignar siguiente posicion valida
            int icon_x,icon_y;

            zxvision_get_next_free_icon_position(&icon_x,&icon_y);

            zxvision_set_configurable_icon_position(icono_seleccionado,icon_x,icon_y);



            zxdesktop_configurable_icons_list[icono_seleccionado].status=ZXDESKTOP_CUSTOM_ICON_EXISTS;
        }
    }


}

void menu_zxdesktop_set_configurable_icons_rename(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf("Rename",zxdesktop_configurable_icons_list[valor_opcion].text_icon,MAX_LENGTH_TEXT_ICON);
}

void menu_zxdesktop_set_configurable_icons_change_parameters(MENU_ITEM_PARAMETERS)
{
    menu_ventana_scanf("Parameters",zxdesktop_configurable_icons_list[valor_opcion].extra_info,PATH_MAX);
    zxdesktop_configurable_icons_clear_cache_bitmap(valor_opcion);
}





zxvision_window menu_zxdesktop_set_alternate_bitmap_icon_ventana;

#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA 0
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_ACCION 1
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_VENTANA 2
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_DISPOSITIVOS 3
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_BOTON 4
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_MAQUINAS 5
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_OTROS 6
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_REMOVE_ALTERNATE 100



int menu_zxdesktop_set_alternate_bitmap_icon_overlay_tipo_opcion=0;
int menu_zxdesktop_set_alternate_bitmap_icon_overlay_indice_opcion=0;

void menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada(struct s_menu_item *m)
{
    int tipo_opcion=(m->valor_opcion) & 0xFF;
    int indice_opcion=(m->valor_opcion) >> 8;
    //printf("%s tipo: %d indice: %d\n",m->texto_opcion,tipo_opcion,indice_opcion);

    //Pasamos estos parametros a variables globales para que las pueda leer la funcion de overlay
    menu_zxdesktop_set_alternate_bitmap_icon_overlay_tipo_opcion=tipo_opcion;
    menu_zxdesktop_set_alternate_bitmap_icon_overlay_indice_opcion=indice_opcion;

}

//Para hacer un preview del boton
void menu_zxdesktop_set_alternate_bitmap_icon_putpixel(z80_int *destino GCC_UNUSED,int x,int y,int ancho GCC_UNUSED,int alto GCC_UNUSED,int color)
{
    zxvision_putpixel(&menu_zxdesktop_set_alternate_bitmap_icon_ventana,x,y,color);
}


#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_ANCHO_VENTANA 29
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_ALTO_VENTANA 20

//Ubicar el boton hacia la derecha de la ventana
#define ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_OFFSET_BUTTON (ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_ANCHO_VENTANA-(ZESARUX_ASCII_LOGO_ANCHO/menu_char_width)-2)



void menu_zxdesktop_set_alternate_bitmap_icon_overlay(void)
{


    zxvision_window *ventana;
    ventana=&menu_zxdesktop_set_alternate_bitmap_icon_ventana;




    menu_speech_set_tecla_pulsada(); //Si no, envia continuamente todo ese texto a speech

    //si ventana minimizada, no ejecutar todo el codigo de overlay
    if (ventana->is_minimized) return;


    char **puntero_bitmap=NULL;

    int indice_opcion=menu_zxdesktop_set_alternate_bitmap_icon_overlay_indice_opcion;
    int tipo_opcion=menu_zxdesktop_set_alternate_bitmap_icon_overlay_tipo_opcion;

    //Acciones
    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_ACCION) {
        puntero_bitmap=defined_direct_functions_array[indice_opcion].bitmap_button;
        puntero_bitmap=alter_zesarux_ascii_logo(puntero_bitmap);
    }

    //Ventanas
    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_VENTANA) {
        puntero_bitmap=zxvision_known_window_names_array[indice_opcion].bitmap_button;
    }

    //Dispositivos
    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_DISPOSITIVOS) {
        int indice_device=indice_opcion/2;
        int device_activo=0;
        if (indice_opcion %2) device_activo=1;

        if (device_activo) puntero_bitmap=zdesktop_lowericons_array[indice_device].bitmap_active;
        else puntero_bitmap=zdesktop_lowericons_array[indice_device].bitmap_inactive;
    }

    //Botones
    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_BOTON) {
        puntero_bitmap=zxdesktop_buttons_bitmaps[indice_opcion];
    }

    //Otros
    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_OTROS) {
        puntero_bitmap=zxdesktop_other_icons_list[indice_opcion].bitmap;
    }

    if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_MAQUINAS) {
        puntero_bitmap=machines_short_names_id[indice_opcion].bitmap;
    }


    if (puntero_bitmap!=NULL) {

        int offset_x=ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_OFFSET_BUTTON*menu_char_width;
        int offset_y=ventana->offset_y;

        //Desplazar putpixel segun el offset de scroll
        offset_y *=menu_char_height;

        //Primero poner todo el fondo del botón en color blanco
        int x,y;

        for (x=0;x<ZESARUX_ASCII_LOGO_ANCHO;x++) {
            for (y=0;y<ZESARUX_ASCII_LOGO_ALTO;y++) {
                zxvision_putpixel(ventana,offset_x+x,offset_y+y,7);
            }
        }

        //Y dibujar dicho botón
        int nivel_zoom=1;
        screen_put_asciibitmap_generic(puntero_bitmap,NULL,offset_x,offset_y,ZESARUX_ASCII_LOGO_ANCHO,ZESARUX_ASCII_LOGO_ALTO,
            0,0,menu_zxdesktop_set_alternate_bitmap_icon_putpixel,nivel_zoom,0,1);
    }

    //Siempre hará el dibujado de contenido para evitar que cuando esta en background, otra ventana por debajo escriba algo,
    //y entonces como esta no redibuja siempre, al no escribir encima, se sobreescribe este contenido con el de otra ventana
    //En ventanas que no escriben siempre su contenido, siempre deberia estar zxvision_draw_window_contents que lo haga siempre
    zxvision_draw_window_contents(ventana);
}


int menu_zxdesktop_set_alternate_bitmap_icon(void)
{

    int alto_ventana=ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_ALTO_VENTANA;
    int ancho_ventana=ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_ANCHO_VENTANA;

    int x_ventana=menu_center_x()-ancho_ventana/2;
    int y_ventana=menu_center_y()-alto_ventana/2;


    //En este caso creamos un menu tabulado porque necesitamos crear nosotros la ventana antes para
    //poderla hacer mas ancha para ubicar el dibujo del boton seleccionado
    zxvision_window *ventana;

    ventana=&menu_zxdesktop_set_alternate_bitmap_icon_ventana;

    int total_alto=MAX_F_FUNCTIONS+zxvision_count_known_windows()+TOTAL_ZXDESKTOP_MAX_LOWER_BUTTONS*2+EXT_DESKTOP_TOTAL_BUTTONS+zxdesktop_other_icons_count_list()+count_total_machine_id();

    //printf("total_alto %d\n",total_alto);

    //Separadores
    total_alto +=6*2;

    //Item remove alternate
    total_alto +=2;

    //Item ESC
    total_alto ++;

    zxvision_new_window(ventana,x_ventana,y_ventana,ancho_ventana,alto_ventana,
                            ancho_ventana-1,total_alto,menu_get_string_language("Change Bitmap"));

    //Decir que siempre hay que borrar cache al refrescar, especial en el caso de accion por defecto y que no tiene dibujo
    ventana->must_clear_cache_on_draw=1;
    zxvision_draw_window(ventana);



    int opcion_seleccionada=0;


    //cambio overlay
    zxvision_set_window_overlay(ventana,menu_zxdesktop_set_alternate_bitmap_icon_overlay);

    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;

    char buffer_texto[MAX_NAME_WINDOW_GEOMETRY]; //Este MAX_NAME_WINDOW_GEOMETRY es el nombre mas grande de todos los usados

    int linea=0;

     //Acciones
    menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Actions ---","--- Acciones ---","--- Accions ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    int i;


    for (i=0;i<MAX_F_FUNCTIONS;i++) {

        sprintf (buffer_texto,"%s",defined_direct_functions_array[i].texto_funcion);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);

        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_ACCION+256*i);
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);
    }

    //Ventanas
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Windows ---","--- Ventanas ---","--- Finestres ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);


    for (i=0;zxvision_known_window_names_array[i].start!=NULL;i++) {
        sprintf (buffer_texto,"%s",zxvision_known_window_names_array[i].nombre);
        //printf("Agregando ventana %s\n",buffer_texto);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_VENTANA+256*i);
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);
    }


    //Dispositivos
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Devices ---","--- Dispositivos ---","--- Dispositius ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);


    for (i=0;i<TOTAL_ZXDESKTOP_MAX_LOWER_BUTTONS;i++) {
        sprintf (buffer_texto,"%s inactive",zdesktop_lowericons_array[i].device_name);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        //i*2 porque el valor par es device inactivo, el impar el activo
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_DISPOSITIVOS+256*(i*2));
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);

        sprintf (buffer_texto,"%s active",zdesktop_lowericons_array[i].device_name);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        //i*2 porque el valor par es device inactivo, el impar el activo
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_DISPOSITIVOS+256*(i*2+1));
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    }

    //Botones
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Buttons ---","--- Botones ---","--- Butons ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);


    for (i=0;i<EXT_DESKTOP_TOTAL_BUTTONS;i++) {
        sprintf (buffer_texto,"Button %d",i);
        //printf("Agregando ventana %s\n",buffer_texto);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_BOTON+256*i);
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);
    }



    //Maquinas
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Machines ---","--- Máquinas ---","--- Màquines ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    i=0;

    while (machines_short_names_id[i].machine_id>=0) {
        sprintf (buffer_texto,"%s",machines_short_names_id[i].machine_name);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_MAQUINAS+256*i);
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);

        i++;
    }

    //Otros
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"--- Others ---","--- Otros ---","--- Altres ---");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);


    for (i=0;zxdesktop_other_icons_list[i].bitmap!=NULL;i++) {
        sprintf (buffer_texto,"%s",zxdesktop_other_icons_list[i].name);
        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
        menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
        menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_OTROS+256*i);
        menu_add_item_menu_tabulado(array_menu_common,1,linea++);
    }

    //Remove alternate
    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,"Set default bitmap","Definir bitmap por defecto","Establir bitmap per defecte");
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_REMOVE_ALTERNATE);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);



    menu_add_item_menu_separator(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);

    menu_add_ESC_item(array_menu_common);
    menu_add_item_menu_valor_opcion(array_menu_common,ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_NADA);
    menu_add_item_menu_seleccionado(array_menu_common,menu_zxdesktop_set_alternate_bitmap_funcion_seleccionada);
    menu_add_item_menu_tabulado(array_menu_common,1,linea++);


    retorno_menu=menu_dibuja_menu_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Change Bitmap");

    //restauramos modo normal de texto de menu


    //En caso de menus tabulados, suele ser necesario esto. Si no, la ventana se quedaria visible


    //Asumimos que se pulsa ESC
    int valor_retorno=-1;


    if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
        //Si se pulsa Enter
        valor_retorno=item_seleccionado.valor_opcion;

    }


    //En caso de menus tabulados, es responsabilidad de este de liberar ventana
    zxvision_destroy_window(ventana);

    return valor_retorno;

}


void menu_zxdesktop_set_configurable_icons_change_alternate_bitmap(MENU_ITEM_PARAMETERS)
{
    //menu_ventana_scanf("Bitmap",zxdesktop_configurable_icons_list[valor_opcion].alternate_bitmap,ALTERNATE_BITMAP_NAME_LENGTH);
    int valor_retorno=menu_zxdesktop_set_alternate_bitmap_icon();

    //Quiza retornar:
    //entre 0-999 bitmaps de acciones
    //entre 0-999 bitmaps de ventanas
    //entre 0-999 bitmaps de devices
    //entre 0-999 bitmaps de botones
    //entre 0-999 bitmaps de otros
    //O tambien quiza que menu_zxdesktop_set_alternate_bitmap_icon retorne tal cual la string adecuada
    //segun parametro de menu item si 0 es accion, 1 ventana, 2 devices etc
    //Ese mismo parametro servira a la funcion de overlay para saber que redibujar

    char alternate_bitmap_string[ALTERNATE_BITMAP_NAME_LENGTH]="";

    if (valor_retorno>=0) {

        int tipo_opcion=(valor_retorno) & 0xFF;
        int indice_opcion=(valor_retorno) >> 8;

        //Acciones
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_ACCION) {
            strcpy(alternate_bitmap_string,defined_direct_functions_array[indice_opcion].texto_funcion);
        }

        //Ventanas
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_VENTANA) {
            sprintf(alternate_bitmap_string,"w %s",zxvision_known_window_names_array[indice_opcion].nombre);
        }

        //Dispositivos
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_DISPOSITIVOS) {
            int indice_device=indice_opcion/2;
            int device_activo=0;
            if (indice_opcion %2) device_activo=1;

            sprintf(alternate_bitmap_string,"d %d%s",device_activo,zdesktop_lowericons_array[indice_device].device_name);
        }

        //Botones
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_BOTON) {
            sprintf(alternate_bitmap_string,"b %d",indice_opcion);
        }

        //Otros
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_OTROS) {
            sprintf(alternate_bitmap_string,"o %s",zxdesktop_other_icons_list[indice_opcion].name);
        }

        //Maquinas
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_MAQUINAS) {
            sprintf(alternate_bitmap_string,"m %s",machines_short_names_id[indice_opcion].machine_name);
        }

        //Quitar el alternate bitmap
        if (tipo_opcion==ZXDESKTOP_DEFINE_ALTERNATE_BITMAP_TIPO_OPCION_REMOVE_ALTERNATE) {
            zxdesktop_configurable_icons_list[valor_opcion].alternate_bitmap[0]=0;
        }

        if (alternate_bitmap_string[0]) strcpy(zxdesktop_configurable_icons_list[valor_opcion].alternate_bitmap,alternate_bitmap_string);

    }


    zxdesktop_configurable_icons_clear_cache_bitmap(valor_opcion);
}



void menu_zxdesktop_set_configurable_icons_move_trash(MENU_ITEM_PARAMETERS)
{
    zxvision_move_configurable_icon_to_trash(valor_opcion);
}

void menu_zxdesktop_set_configurable_icons_view(MENU_ITEM_PARAMETERS)
{
    menu_file_viewer_read_file("Text file view",zxdesktop_configurable_icons_list[valor_opcion].extra_info);
}

void menu_zxdesktop_set_configurable_icons_info(MENU_ITEM_PARAMETERS)
{
    file_utils_info_file(zxdesktop_configurable_icons_list[valor_opcion].extra_info);
}

void menu_zxdesktop_set_configurable_icons_create_link_to_machine(MENU_ITEM_PARAMETERS)
{

    zxvision_add_configurable_icon_by_id_action_and_auto_extra(F_FUNCION_SET_MACHINE);

}

void menu_zxdesktop_set_configurable_icons_modify_help_sendkeys(MENU_ITEM_PARAMETERS)
{
    zxvision_generic_message("Help SendKeysMenu","This icon opens the menu and simulate pressing keys specified on the icon parameters\n"
        "You can, for example, send keys 'la' to open Help Menu-> About\n"
        "There's a special key, @, that simulates pressing ESC to close menus");

}

void menu_machine_description(MENU_ITEM_PARAMETERS)
{
    zxvision_generic_message("Machine description",get_machine_description(current_machine_type));
}

void menu_zxdesktop_set_configurable_icons_close_window(MENU_ITEM_PARAMETERS)
{
    //printf("ventana: %s\n",zxdesktop_configurable_icons_list[valor_opcion].extra_info);
    zxvision_window *ventana_buscada=zxvision_find_window_in_background(zxdesktop_configurable_icons_list[valor_opcion].extra_info);

    if (ventana_buscada!=NULL) {
        zxvision_window_delete_this_window(ventana_buscada);
    }
}

void menu_zxdesktop_set_configurable_icons_duplicate_icon(MENU_ITEM_PARAMETERS)
{
    int indice_icono=valor_opcion;

    int indice_funcion=zxdesktop_configurable_icons_list[indice_icono].indice_funcion;

    int indice_icono_nuevo=zxvision_add_configurable_icon(indice_funcion);

    if (indice_icono_nuevo>=0) {
        strcpy(zxdesktop_configurable_icons_list[indice_icono_nuevo].text_icon,zxdesktop_configurable_icons_list[indice_icono].text_icon);
        strcpy(zxdesktop_configurable_icons_list[indice_icono_nuevo].extra_info,zxdesktop_configurable_icons_list[indice_icono].extra_info);
        strcpy(zxdesktop_configurable_icons_list[indice_icono_nuevo].alternate_bitmap,zxdesktop_configurable_icons_list[indice_icono].alternate_bitmap);

        zxdesktop_configurable_icons_clear_cache_bitmap(indice_icono_nuevo);

    }

}

void menu_zxdesktop_set_configurable_icons_modify(MENU_ITEM_PARAMETERS)
{

    int indice_funcion=zxdesktop_configurable_icons_list[valor_opcion].indice_funcion;
    enum defined_f_function_ids id_funcion=menu_da_accion_direct_functions_indice(indice_funcion);


    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int opcion_seleccionada=0;
    int retorno_menu;

    //No estar en bucle
    //do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_rename,NULL,
            "R~~ename","R~~enombrar","R~~enombrar");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        menu_add_item_menu_shortcut(array_menu_common,'e');

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_duplicate_icon,NULL,
            "~~Duplicate icon","~~Duplicar icono","~~Duplicar icona");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        menu_add_item_menu_shortcut(array_menu_common,'d');

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_choose,NULL,
            "Change type","Cambiar tipo","Canviar tipus");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        //menu_add_item_menu_shortcut(array_menu_common,'t');


        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_change_parameters,NULL,
            "~~Parameters","~~Parámetros","~~Paràmetres");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        menu_add_item_menu_shortcut(array_menu_common,'p');

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_change_alternate_bitmap,NULL,
            "Change ~~Bitmap","Cambiar ~~Bitmap","Canviar ~~Bitmap");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        menu_add_item_menu_shortcut(array_menu_common,'b');



        //Si icono es de ventana y es una ventana abierta, permitir cerrar
        if (id_funcion==F_FUNCION_OPEN_WINDOW) {
            zxvision_window *ventana_buscada=zxvision_find_window_in_background(zxdesktop_configurable_icons_list[valor_opcion].extra_info);

            if (ventana_buscada!=NULL) {

                menu_add_item_menu_separator(array_menu_common);

                menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_close_window,NULL,
                    "Close Window","Cerrar Ventana","Tancar Finestra");
                menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
            }
        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_move_trash,NULL,
            "Move to Trash","Mover a Papelera","Moure a Paperera");
        menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
        //menu_add_item_menu_shortcut(array_menu_common,'m');


        //Si el icono es enlace a archivo
        if (id_funcion==F_FUNCION_DESKTOP_SNAPSHOT ||
            id_funcion==F_FUNCION_DESKTOP_TAPE ||
            id_funcion==F_FUNCION_DESKTOP_GENERIC_SMARTLOAD) {

            menu_add_item_menu_separator(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_view,NULL,
                "~~View","~~Ver","~~Veure");
            menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
            menu_add_item_menu_shortcut(array_menu_common,'v');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_info,NULL,
                "~~Info","~~Info","~~Info");
            menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);
            menu_add_item_menu_shortcut(array_menu_common,'i');

        }

        //Si icono es my machine
        if (id_funcion==F_FUNCION_DESKTOP_MY_MACHINE) {

            menu_add_item_menu_separator(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_machine_description,NULL,
                "Machine description","Descripción máquina","Descripció màquina");

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_machine_selection,NULL,
                "Select ~~Machine","Elige ~~Máquina","Escull ~~Màquina");
            menu_add_item_menu_shortcut(array_menu_common,'m');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_storage,NULL,
                "S~~torage","Almacenamien~~to","Emmagatzemamen~~t");
            menu_add_item_menu_shortcut(array_menu_common,'t');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_help_show_keyboard,NULL,
                "~~Virtual Keyboard","Teclado ~~Virtual","Teclat ~~Virtual");
            menu_add_item_menu_shortcut(array_menu_common,'v');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_hardware_settings,NULL,
                "~~Hardware settings","Opciones ~~Hardware","Opcions ~~Hardware");
            menu_add_item_menu_shortcut(array_menu_common,'h');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_debug_registers,NULL,
                "Debug ~~CPU","Debug ~~CPU","Debug ~~CPU");
            menu_add_item_menu_shortcut(array_menu_common,'c');

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_debug_reset,NULL,
                "~~Reset CPU","~~Reset CPU","~~Reset CPU");

            //TODO: necesario esto???
            menu_add_item_menu_valor_opcion(array_menu_common,valor_opcion);

            menu_add_item_menu_shortcut(array_menu_common,'r');


            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_create_link_to_machine,
                NULL,"Create Icon on DAVID Desktop","Crear Icono en DAVID Desktop","Crear Icona a DAVID Desktop");

        }

        //Si icono es send keys, agregar ayuda
        if (id_funcion==F_FUNCION_SEND_KEYS_MENU) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_modify_help_sendkeys,NULL,
                "Help","Ayuda","Ajuda");
        }

        //Si icono es Papelera
        if (id_funcion==F_FUNCION_DESKTOP_TRASH) {

            menu_add_item_menu_separator(array_menu_common);

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_trash_empty,NULL,
                "Empty Trash","Vaciar Papelera","Buidar Paperera");

        }

        menu_add_item_menu_separator(array_menu_common);
        menu_add_ESC_item(array_menu_common);
        retorno_menu=menu_dibuja_menu_no_title_lang(&opcion_seleccionada,&item_seleccionado,array_menu_common,"Properties" );

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    //No estar en bucle
    //} while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

    //Y decir que el siguiente menu ya no se abre desde boton y por tanto no se posiciona debajo del boton
    //Antes se quitaba el flag tambien en menu_dibuja_menu, pero ya no. Asi conseguimos que todos los menus
    //que se abran dependiendo del boton, queden debajo de dicho boton
    zxvision_reset_set_next_menu_position();


}

//Definir icono de DAVID desktop a accion
void menu_zxdesktop_set_configurable_icons(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_inicial(&array_menu_common,"",MENU_OPCION_UNASSIGNED,NULL,NULL);

        menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_add_configurable_icons_menu_item,NULL,"Add next");

        char buffer_texto[100];

        int i;
        for (i=0;i<MAX_ZXDESKTOP_CONFIGURABLE_ICONS;i++) {

            //int indice_tabla=defined_buttons_functions_array[i];

            int indice_funcion=zxdesktop_configurable_icons_list[i].indice_funcion;
            char estado_icono[30];

            if (zxdesktop_configurable_icons_list[i].status==ZXDESKTOP_CUSTOM_ICON_NOT_EXISTS) {
                strcpy(estado_icono,"Not Exists");
            }
            else if (zxdesktop_configurable_icons_list[i].status==ZXDESKTOP_CUSTOM_ICON_EXISTS) {
                strcpy(estado_icono,"Exists ");
            }
            else if (zxdesktop_configurable_icons_list[i].status==ZXDESKTOP_CUSTOM_ICON_DELETED) {
                strcpy(estado_icono,"Deleted");
            }
            else {
                //otros casos??
                strcpy(estado_icono,"Unknown");
            }

            sprintf (buffer_texto,"Icon %2d %4d,%4d %s [%s]",i,zxdesktop_configurable_icons_list[i].pos_x,zxdesktop_configurable_icons_list[i].pos_y,
                    estado_icono,defined_direct_functions_array[indice_funcion].texto_funcion);


            //if (i==0) menu_add_item_menu_inicial_format(&array_menu_common,MENU_OPCION_NORMAL,NULL,NULL,buffer_texto);
            menu_add_item_menu_format(array_menu_common,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons_modify,NULL,buffer_texto);

            menu_add_item_menu_valor_opcion(array_menu_common,i);


        }


        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu_dialogo_no_title_lang(&zxdesktop_set_configurable_icons_opcion_seleccionada,&item_seleccionado,array_menu_common,"Set Icons" );





        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}

void menu_ext_desk_settings_configurable_icons_enabled(MENU_ITEM_PARAMETERS)
{
    zxdesktop_configurable_icons_enabled.v ^=1;

    if (zxdesktop_configurable_icons_enabled_and_visible()) {
        //Crear iconos por defecto si hace falta
        create_default_zxdesktop_configurable_icons();
    }
}

void menu_zxdesktop_degraded_inverted(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_degraded_inverted.v ^=1;
}

void menu_ext_desk_settings_empty_trash_exit(MENU_ITEM_PARAMETERS)
{
    zxdesktop_empty_trash_on_exit.v ^=1;
}

void menu_ext_desk_settings_show_app_open(MENU_ITEM_PARAMETERS)
{
    zxdesktop_icon_show_app_open.v ^=1;
}


void menu_ext_desk_settings_automatic_reorder_icons(MENU_ITEM_PARAMETERS)
{
    zxdesktop_automatic_reorder_icons.v ^=1;

    zxvision_reorder_configurable_icons_if_auto();
}

void menu_ext_desk_settings_align_grid_icons(MENU_ITEM_PARAMETERS)
{
    david_desktop_align_to_grid_icons.v ^=1;

    zxvision_reorder_configurable_icons_if_auto();
}


void menu_zxdesktop_set_stroke_color(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_color_contorno_iconos++;
    if (menu_ext_desktop_color_contorno_iconos==16) menu_ext_desktop_color_contorno_iconos=0;
}

void menu_ext_desk_settings_configurable_icons_background_color_follow_gui(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_configurable_icons_background_color_follow_gui.v ^=1;
}

void menu_ext_desk_settings_configurable_icons_background_color(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_configurable_icons_background_color++;
    if (menu_ext_desktop_configurable_icons_background_color==16) menu_ext_desktop_configurable_icons_background_color=0;
}

void menu_ext_desk_settings_upper_buttons_background_color_follow_gui(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_upper_buttons_background_color_follow_gui.v ^=1;
}

void menu_ext_desk_settings_upper_buttons_background_color(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_upper_buttons_background_color++;
    if (menu_ext_desktop_upper_buttons_background_color==16) menu_ext_desktop_upper_buttons_background_color=0;
}

void menu_ext_desk_settings_lower_buttons_background_color_follow_gui(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_lower_buttons_background_color_follow_gui.v ^=1;
}

void menu_ext_desk_settings_lower_buttons_background_color(MENU_ITEM_PARAMETERS)
{
    menu_ext_desktop_lower_buttons_background_color++;
    if (menu_ext_desktop_lower_buttons_background_color==16) menu_ext_desktop_lower_buttons_background_color=0;
}


void menu_ext_desktop_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_ext_desktop_settings;
    menu_item item_seleccionado;
    int retorno_menu;

    do {

        menu_add_item_menu_inicial_format(&array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_enable,menu_ext_desktop_cond,"Enabled");
        menu_add_item_menu_spanish_catalan(array_menu_ext_desktop_settings,"Activado","Activat");
        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(screen_ext_desktop_enabled ? 'X' : ' ' ) );

        if (screen_ext_desktop_enabled) {
            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                "Info. Size: ","Info. Tamaño: ","Info. Tamany: ");
            menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%4d X %4d]",zxdesktop_width,zxdesktop_height);
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_width,menu_ext_desktop_cond,
                "Increase Width","Incrementar Ancho","Incrementar Ample");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Increase the width of the DAVID Desktop space");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Final width is this value in pixels X current horizontal zoom");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_custom_width,menu_ext_desktop_cond,
                "Specify Width","Especificar Ancho","Especificar Ample");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Sets the width of the DAVID Desktop space");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Final width is this value in pixels X current horizontal zoom");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
            menu_add_item_menu_genera_ventana(array_menu_ext_desktop_settings);
            menu_add_item_menu_se_cerrara(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_height,menu_ext_desktop_cond,
                "Increase Height","Incrementar Altura","Incrementar Alçada");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Increase the height of the DAVID Desktop space");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Final height is this value in pixels X current vertical zoom");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_custom_height,menu_ext_desktop_cond,
                "Specify Height","Especificar Altura","Especificar Alçada");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Sets the height of the DAVID Desktop space");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Final height is this value in pixels X current vertical zoom");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
            menu_add_item_menu_genera_ventana(array_menu_ext_desktop_settings);
            menu_add_item_menu_se_cerrara(array_menu_ext_desktop_settings);



            menu_add_item_menu_separator(array_menu_ext_desktop_settings);
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);



            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_placemenu,NULL,
                "Open Menu on DAVID Desktop","Abrir menú en DAVID Desktop","Obrir menú al DAVID Desktop");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(screen_ext_desktop_place_menu ? 'X' : ' ' ) );
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Try to place new menu items on the DAVID Desktop space");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Try to place new menu items on the DAVID Desktop space");
        }

        menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_switch_button,NULL,
            "Footer +/- buttons","Botones +/- en pie de pagina","Botons +/- al peu de pagina");
        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_switch_button_enabled.v ? 'X' : ' ' ) );
        menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Enable buttons on footer to enlarge/reduce DAVID Desktop (visible when menu closed)");
        menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Enable buttons on footer to enlarge/reduce DAVID Desktop (visible when menu closed)");
        menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);


        if (screen_get_ext_desktop_height_zoom()>=ZXDESKTOP_MINIMUM_HEIGHT_SHOW_FRAME) {
            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_frame_emulated_display,NULL,
                "Frame on emulated display","Recuadro en pantalla emulada","Requadre a la pantalla emulada");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(!zxdesktop_disable_show_frame_around_display ? 'X' : ' ' ) );
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Enable showing a frame around the emulated machine display");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Enable showing a frame around the emulated machine display");
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
        }

        if (screen_ext_desktop_enabled) {

            menu_add_item_menu_separator(array_menu_ext_desktop_settings);

            if (zxvision_topbar_menu_enabled.v==0) {

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                    "--- Upper Buttons ---","--- Botones Superiores--","--- Botons superiors ---");

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_direct_upper_buttons,NULL,
                    "Enable","Activar","Activar");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_zxdesktop_upper_buttons_enabled.v ? 'X' : ' ' ) );
                //menu_add_item_menu_shortcut(array_menu_ext_desktop_settings,'d');

                if (menu_zxdesktop_upper_buttons_enabled.v) {
                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_upper_transparent,NULL,
                        "Force background color","Forzar color de fondo","Forçar color de fons");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_transparent_upper_buttons.v ? ' ' : 'X' ) );
                    menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);


                    if (menu_ext_desktop_transparent_upper_buttons.v==0) {
                        menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_upper_buttons_background_color_follow_gui,NULL,
                            "Background color follow GUI style","Color de fondo sigue estilo GUI","Color de fons segueix estil GUI");
                        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_upper_buttons_background_color_follow_gui.v ? 'X' : ' ' ) );
                        menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                        if (menu_ext_desktop_upper_buttons_background_color_follow_gui.v==0) {
                            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_upper_buttons_background_color,NULL,
                                "Background color","Color de fondo","Color de fons");
                            menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[menu_ext_desktop_upper_buttons_background_color]);
                            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
                            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
                        }

                    }



                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_upper_box,NULL,
                        "Box","Caja","Caixa");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_disable_box_upper_buttons.v ? ' ' : 'X' ) );
                    menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_set_userdef_buttons_functions,NULL,
                        "    Customize ~~buttons","    Personalizar ~~botones","    Personalitzar ~~botons");
                    menu_add_item_menu_shortcut(array_menu_ext_desktop_settings,'b');
                    //menu_add_item_menu_tiene_submenu(array_menu_ext_desktop_settings);
                    menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
                    menu_add_item_menu_genera_ventana(array_menu_ext_desktop_settings);
                    menu_add_item_menu_se_cerrara(array_menu_ext_desktop_settings);

                }

                menu_add_item_menu_separator(array_menu_ext_desktop_settings);
            }



            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                "--- Lower Buttons ---","--- Botones Inferiores ---","--- Botons inferiors ---");

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_direct_lower_buttons,NULL,
                "Enable","Activar","Activar");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_zxdesktop_lower_buttons_enabled.v ? 'X' : ' ' ) );
            //menu_add_item_menu_shortcut(array_menu_ext_desktop_settings,'d');

            if (menu_zxdesktop_lower_buttons_enabled.v) {

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_lower_transparent,NULL,
                    "Force background color","Forzar color de fondo","Forçar color de fons");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_transparent_lower_buttons.v ? ' ' : 'X' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                if (menu_ext_desktop_transparent_lower_buttons.v==0) {
                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_lower_buttons_background_color_follow_gui,NULL,
                        "Background color follow GUI style","Color de fondo sigue estilo GUI","Color de fons segueix estil GUI");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_lower_buttons_background_color_follow_gui.v ? 'X' : ' ' ) );
                    menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                    if (menu_ext_desktop_lower_buttons_background_color_follow_gui.v==0) {
                        menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_lower_buttons_background_color,NULL,
                            "Background color","Color de fondo","Color de fons");
                        menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[menu_ext_desktop_lower_buttons_background_color]);
                        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
                        menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
                    }

                }

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_lower_box,NULL,
                    "Box","Caja","Caixa");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_disable_box_lower_buttons.v ? ' ' : 'X' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

            }

            menu_add_item_menu_separator(array_menu_ext_desktop_settings);


            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                "--- Icons on DAVID Desktop ---","--- Iconos en DAVID Desktop ---","--- Icones al DAVID Desktop ---");
            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_enabled,NULL,
                "Enable","Activar","Activar");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_configurable_icons_enabled.v ? 'X' : ' ' ) );


            if (zxdesktop_configurable_icons_enabled.v) {


                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_transparent,NULL,
                    "Force background color","Forzar color de fondo","Forçar color de fons");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_transparent_configurable_icons.v ? ' ' : 'X' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                if (menu_ext_desktop_transparent_configurable_icons.v==0) {
                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_background_color_follow_gui,NULL,
                        "Background color follow GUI style","Color de fondo sigue estilo GUI","Color de fons segueix estil GUI");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_configurable_icons_background_color_follow_gui.v ? 'X' : ' ' ) );
                    menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                    if (menu_ext_desktop_configurable_icons_background_color_follow_gui.v==0) {
                        menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_background_color,NULL,
                            "Background color","Color de fondo","Color de fons");
                        menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[menu_ext_desktop_configurable_icons_background_color]);
                        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
                        menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
                    }

                }

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_text_background,NULL,
                    "Text background","Fondo de texto","Fons de text");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_configurable_icons_text_background.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_configurable_icons_short_text,NULL,
                    "Short text","Texto corto","Text curt");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_configurable_icons_short_text.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_automatic_reorder_icons,NULL,
                    "Automatic order icons","Ordenar iconos automáticamente","Ordenar icones automàticament");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_automatic_reorder_icons.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_align_grid_icons,NULL,
                    "Align icons to grid","Alinear iconos a rejilla","Alinear icones a reixeta");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(david_desktop_align_to_grid_icons.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_show_app_open,NULL,
                    "Show indicators for open apps","Mostrar indicadores en apps abiertas","Mostrar indicadors en apps obertes");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_icon_show_app_open.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_empty_trash_exit,NULL,
                    "Empty trash on exit","Vaciar papelera al salir","Buidar paperera al sortir");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_empty_trash_on_exit.v ? 'X' : ' ' ) );
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);


                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_set_configurable_icons,NULL,
                    "    Modify icons","    Modificar iconos","    Modificar icones");
                //menu_add_item_menu_tiene_submenu(array_menu_ext_desktop_settings);
                //menu_add_item_menu_se_cerrara(array_menu_ext_desktop_settings);
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
                menu_add_item_menu_genera_ventana(array_menu_ext_desktop_settings);
                menu_add_item_menu_se_cerrara(array_menu_ext_desktop_settings);

            }

            menu_add_item_menu_separator(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,NULL,NULL,
                "Stroke on icons","Contorno en iconos","Contorn en icones");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_contorno_iconos.v ? 'X' : ' ' ) );
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Sets a stroke on icons");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Sets a stroke on icons, useful to avoid blending with DAVID Desktop");
            menu_add_item_menu_opcion_conmuta(array_menu_ext_desktop_settings,&menu_ext_desktop_contorno_iconos);
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);

            if (menu_ext_desktop_contorno_iconos.v) {
                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_set_stroke_color,NULL,
                        "Stroke Color","Color contorno","Color contorn");
                menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[menu_ext_desktop_color_contorno_iconos]);
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            }

            menu_add_item_menu_separator(array_menu_ext_desktop_settings);

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_SEPARADOR,NULL,NULL,
                "--- Background ---","--- Fondo ---","--- Fons ---");

            char fill_type_name[32];
            int seleccion_primary=0;
            int seleccion_secondary=0;
            switch (menu_ext_desktop_fill) {
                //solid, rainbow, punteado, ajedrez
                case 0:
                    strcpy(fill_type_name,"Solid");
                    seleccion_primary=1;
                break;

                case 1:
                    strcpy(fill_type_name,"Rainbow");
                break;

                case 2:
                    strcpy(fill_type_name,"RainbowAlive");
                break;

                case 3:
                    strcpy(fill_type_name,"Dots");
                    seleccion_primary=1;
                    seleccion_secondary=1;
                break;

                case 4:
                    strcpy(fill_type_name,"Chess");
                    seleccion_primary=1;
                    seleccion_secondary=1;
                break;

                case 5:
                    strcpy(fill_type_name,"Grid");
                    seleccion_primary=1;
                    seleccion_secondary=1;
                break;

                case 6:
                    strcpy(fill_type_name,"Random");
                break;

                case 7:
                    strcpy(fill_type_name,"Degraded");
                    seleccion_primary=1;
                break;


                default:
                    strcpy(fill_type_name,"Unknown");
                break;

            }

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_filltype,NULL,
                "~~Fill type","Tipo ~~fill","Tipus ~~farcit");
            menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",fill_type_name);
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_ext_desktop_settings,'f');

            if (seleccion_primary) {
                //en tipo degraded, no tiene sentido mostrar los colores bright
                int color_primario=menu_ext_desktop_fill_first_color;
                if (menu_ext_desktop_fill==7) color_primario &=7;
                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_fillcolor,NULL,
                        "Primary Fill Color","Color primario relleno","Color primari de farciment");
                menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[color_primario]);
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            }

            if (menu_ext_desktop_fill==7) {
                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_degraded_inverted,NULL,
                    "Inverted Degraded","Degradado invertido","Degradat invertit");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(menu_ext_desktop_degraded_inverted.v ? 'X' : ' ' ));
                menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);
            }

            if (seleccion_secondary) {
                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_ext_desk_settings_fillcolor_second,NULL,
                    "Secondary Fill Color","Color secundario relleno","Color secundari de farciment");
                menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",spectrum_colour_names[menu_ext_desktop_fill_second_color]);
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            }

            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,NULL,NULL,
                "Render emulated display","Renderizar pantalla emulada","Renderitzar pantalla emulada");
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_render_emulated_display.v ? 'X' : ' ' ));
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Render emulated display on DAVID Desktop background, only available for ZX Spectrum. Uses lots of CPU!");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Render emulated display on DAVID Desktop background, only available for ZX Spectrum. Uses lots of CPU!");
            menu_add_item_menu_opcion_conmuta(array_menu_ext_desktop_settings,&zxdesktop_render_emulated_display);
            menu_add_item_menu_es_avanzado(array_menu_ext_desktop_settings);


            if (zxdesktop_render_emulated_display.v==0) {


            char string_back_scr_shown[20];
            menu_tape_settings_trunc_name(zxdesktop_draw_scrfile_name,string_back_scr_shown,20);
            menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile,NULL,
                "~~SCR file","archivo ~~SCR","arxiu ~~SCR");
            menu_add_item_menu_sufijo_format(array_menu_ext_desktop_settings," [%s]",string_back_scr_shown);
            menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_ext_desktop_settings,'s');
            menu_add_item_menu_tooltip(array_menu_ext_desktop_settings,"Sets a SCR file for DAVID Desktop background.");
            menu_add_item_menu_ayuda(array_menu_ext_desktop_settings,"Sets a SCR file for DAVID Desktop background.");

            if (zxdesktop_draw_scrfile_name[0]!=0) {
                menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_enable,NULL,
                    "SCR active","SCR activo","SCR actiu");
                menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_draw_scrfile_enabled ? 'X' : ' ' ));


                if (zxdesktop_draw_scrfile_enabled) {

                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_centered,NULL,
                        "SCR centered","SCR centrado","SCR centrat");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_draw_scrfile_centered ? 'X' : ' ' ));


                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_fillscale,NULL,
                        "SCR autoscale","SCR autoescalar","SCR autoescalar");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_draw_scrfile_fill_scale ? 'X' : ' ' ));


                    if (!zxdesktop_draw_scrfile_fill_scale) {
                        menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_scalefactor,NULL,
                            "SCR scale factor","SCR factor de escala","SCR factor d'escala");
                        menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%d] ",zxdesktop_draw_scrfile_scale_factor);

                    }

                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_mix_background,NULL,
                        "SCR background mix","SCR mezclar con fondo","SCR mesclar amb fons");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_draw_scrfile_mix_background ? 'X' : ' ' ));


                    menu_add_item_menu_en_es_ca(array_menu_ext_desktop_settings,MENU_OPCION_NORMAL,menu_zxdesktop_scrfile_disable_flash,NULL,
                        "SCR allow flash","SCR permitir parpadeo","SCR permetre parpelleig");
                    menu_add_item_menu_prefijo_format(array_menu_ext_desktop_settings,"[%c] ",(zxdesktop_draw_scrfile_disable_flash==0 ? 'X' : ' ' ));


                }


            }

            }

        }


        menu_add_item_menu_separator(array_menu_ext_desktop_settings);

        menu_add_ESC_item(array_menu_ext_desktop_settings);

        retorno_menu=menu_dibuja_menu(&ext_desktop_settings_opcion_seleccionada,&item_seleccionado,array_menu_ext_desktop_settings,
            "DAVID Desktop Settings","Opciones DAVID Desktop","Opcions DAVID Desktop");



        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}


void menu_spectrum_core_reduced(MENU_ITEM_PARAMETERS)
{
    core_spectrum_uses_reduced.v ^=1;

    set_cpu_core_loop();

}





void menu_hardware_top_speed(MENU_ITEM_PARAMETERS)
{
    timer_toggle_top_speed_timer();
}

void menu_turbo_mode(MENU_ITEM_PARAMETERS)
{
    if (cpu_turbo_speed==MAX_CPU_TURBO_SPEED) cpu_turbo_speed=1;
    else cpu_turbo_speed *=2;

    cpu_set_turbo_speed();
}

void menu_zxuno_deny_turbo_bios_boot(MENU_ITEM_PARAMETERS)
{
    zxuno_deny_turbo_bios_boot.v ^=1;
}

void menu_cpu_type(MENU_ITEM_PARAMETERS)
{
    z80_cpu_current_type++;
    if (z80_cpu_current_type>=TOTAL_Z80_CPU_TYPES) z80_cpu_current_type=0;
}


void menu_cpu_ldir_hack(MENU_ITEM_PARAMETERS)
{
    cpu_ldir_lddr_hack_optimized.v ^=1;
}

void menu_tbblue_deny_turbo_rom(MENU_ITEM_PARAMETERS)
{

    tbblue_deny_turbo_rom.v ^=1;
}


void menu_tbblue_deny_turbo_rom_max_allowed(MENU_ITEM_PARAMETERS)
{
    tbblue_deny_turbo_rom_max_allowed *=2;

    if (tbblue_deny_turbo_rom_max_allowed>8) tbblue_deny_turbo_rom_max_allowed=1;
}


void menu_tbblue_deny_turbo_everywhere(MENU_ITEM_PARAMETERS)
{

    tbblue_deny_turbo_everywhere.v ^=1;
}


void menu_tbblue_deny_turbo_everywhere_max_allowed(MENU_ITEM_PARAMETERS)
{
    tbblue_deny_turbo_everywhere_max_allowed *=2;

    if (tbblue_deny_turbo_everywhere_max_allowed>8) tbblue_deny_turbo_everywhere_max_allowed=1;
}

void menu_ql_cpu_turbo(MENU_ITEM_PARAMETERS)
{
    ql_extension_cpu_turbo_enabled ^=1;
}

void menu_cpu_gmx_set_turbo_cpu_speed(MENU_ITEM_PARAMETERS)
{
    scorpion_gmx_set_turbo_speed();
}

void menu_cpu_gmx_set_normal_cpu_speed(MENU_ITEM_PARAMETERS)
{
    scorpion_gmx_set_normal_speed();
}


//menu cpu settings
void menu_cpu_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_cpu_settings;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        //hotkeys usadas: todc

        char buffer_velocidad[40];
        get_cpu_frequency_mhz_string(buffer_velocidad);


        menu_add_item_menu_inicial_format(&array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_turbo_mode,NULL,"~~Turbo [%dX %s MHz]",cpu_turbo_speed,buffer_velocidad);
        menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"    ");
        menu_add_item_menu_shortcut(array_menu_cpu_settings,'t');
        menu_add_item_menu_tooltip(array_menu_cpu_settings,"Changes only the Z80 speed");
        menu_add_item_menu_ayuda(array_menu_cpu_settings,"Changes only the Z80 speed. Do not modify FPS, interrupts or any other parameter. "
                    "Some machines, like ZX-Uno or Chloe, change this setting");


        if (MACHINE_IS_SCORPION_GMX) {
            if (cpu_turbo_speed==1) {
                menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_cpu_gmx_set_turbo_cpu_speed,NULL,
                    "Set GMX Turbo CPU speed","Activar GMX Velocidad Turbo CPU","Activar GMX Velocitat Turbo CPU");
                menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"    ");
            }
            else {
                menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_cpu_gmx_set_normal_cpu_speed,NULL,
                    "Set GMX Normal CPU speed","Activar GMX Velocidad Normal CPU","Activar GMX Velocitat Normal CPU");
                menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"    ");
            }
        }


        if (MACHINE_IS_ZXUNO) {
            //menu_add_item_menu_separator(array_menu_cpu_settings);
            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_zxuno_deny_turbo_bios_boot,NULL,
                "~~Deny turbo on boot","~~Denegar turbo al inicio","~~Denegar turbo a l'inici");
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(zxuno_deny_turbo_bios_boot.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_cpu_settings,'d');
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Denies changing turbo mode when booting ZX-Uno and on bios");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"Denies changing turbo mode when booting ZX-Uno and on bios");
      }

        if (MACHINE_IS_TBBLUE) {

            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_tbblue_deny_turbo_rom,NULL,
                "Limit turbo on ROM","Limitar turbo en la ROM","Limitar turbo a la ROM");
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(tbblue_deny_turbo_rom.v ? 'X' : ' ') );

            //menu_add_item_menu_shortcut(array_menu_cpu_settings,'d');
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Limit changing turbo mode on Next ROM. Useful on slow machines. Can make the boot process to fail");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"Limit changing turbo mode on Next ROM. Useful on slow machines. Can make the boot process to fail");

            if (tbblue_deny_turbo_rom.v) {
                menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_tbblue_deny_turbo_rom_max_allowed,NULL,
                    "Max turbo allowed on ROM","Max turbo permitido en ROM","Max turbo permès a la ROM");
                menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%d] ",tbblue_deny_turbo_rom_max_allowed);
                menu_add_item_menu_tooltip(array_menu_cpu_settings,"Max turbo value allowed on Next ROM.");
                menu_add_item_menu_ayuda(array_menu_cpu_settings,"Max turbo value allowed on Next ROM.");
            }


            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_tbblue_deny_turbo_everywhere,NULL,
                "Limit turbo on everywhere","Limitar turbo en todos sitios","Limitar turbo a tot arreu");
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(tbblue_deny_turbo_everywhere.v ? 'X' : ' ') );

            //menu_add_item_menu_shortcut(array_menu_cpu_settings,'d');
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Limit changing turbo mode on Next everywhere. Useful on slow machines. Can make the boot process to fail");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"Limit changing turbo mode on Next everywhere. Useful on slow machines. Can make the boot process to fail");

            if (tbblue_deny_turbo_everywhere.v) {
                menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_tbblue_deny_turbo_everywhere_max_allowed,NULL,
                    "Max turbo allowed everywhere","Max turbo permitido en general","Max turbo permès en general");
                menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%d] ",tbblue_deny_turbo_everywhere_max_allowed);
                menu_add_item_menu_tooltip(array_menu_cpu_settings,"Max turbo value allowed on Next everywhere.");
                menu_add_item_menu_ayuda(array_menu_cpu_settings,"Max turbo value allowed on Next everywhere.");
            }
      }

        if (!MACHINE_IS_Z88) {
            menu_add_item_menu_format(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_hardware_top_speed,NULL,"[%c] T~~op Speed",(top_speed_timer.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_cpu_settings,'o');
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Runs at maximum speed, when menu closed. Not available on Z88");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"Runs at maximum speed, using 100% of CPU of host machine, when menu closed. "
                        "The display is refreshed 2 times per second. This mode is also entered when loading a real tape and "
                        "accelerate loaders setting is enabled. Not available on Z88");

        }

        if (MACHINE_IS_QL) {
            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_ql_cpu_turbo,NULL,
                "Add CPU_TURBO extension","Agregar extensión CPU_TURBO","Afegir extensió CPU_TURBO");
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(ql_extension_cpu_turbo_enabled ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Add CPU_TURBO extension to Sinclair QL Super Basic to allow to change CPU speed");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"Add CPU_TURBO extension to Sinclair QL Super Basic to allow to change CPU speed. "
                "Requires Reset after enabling or disabling it");
        }

        if (CPU_IS_Z80) {
            menu_add_item_menu_separator(array_menu_cpu_settings);

            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_cpu_type,NULL,
                "Z80 CPU Type","Tipo CPU Z80","Tipus CPU Z80");
            menu_add_item_menu_sufijo_format(array_menu_cpu_settings," [%s]",z80_cpu_types_strings[z80_cpu_current_type]);
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"    ");
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Chooses the cpu type");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"CPU type modifies the way the CPU fires an IM0 interrupt, or the behaviour of opcode OUT (C),0, for example");


            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_cpu_ldir_hack,NULL,
                "Z80 LDIR/LDDR Hack","Truco Z80 LDIR/LDDR","Truc Z80 LDIR/LDDR");
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(cpu_ldir_lddr_hack_optimized.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"EXPERIMENTAL feature! It makes a fast data transference without taking care of timings. Speeds up cpu core");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"EXPERIMENTAL feature! It makes a fast data transference without taking care of timings. Speeds up cpu core");
        }

        if (MACHINE_IS_SPECTRUM) {
            menu_add_item_menu_separator(array_menu_cpu_settings);

            menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,menu_spectrum_core_reduced,NULL,
                "Spectrum ~~core","~~Core Spectrum","~~Core Spectrum");
            menu_add_item_menu_sufijo_format(array_menu_cpu_settings," [%s]",(core_spectrum_uses_reduced.v ? "Reduced" : "Normal") );
            menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"    ");
            menu_add_item_menu_shortcut(array_menu_cpu_settings,'c');
            menu_add_item_menu_tooltip(array_menu_cpu_settings,"Switches between the normal Spectrum core or the reduced core");
            menu_add_item_menu_ayuda(array_menu_cpu_settings,"When using the Spectrum reduced core, the following features are NOT available or are NOT properly emulated:\n"
                "Debug t-states, Char detection, +3 Disk, Floppy interfaces, Save to tape, Divide, Divmmc, Multiface, RZX, Raster interrupts, ZX-Uno DMA, TBBlue DMA, Datagear DMA, TBBlue Copper, Audio DAC, Stereo AY, Video out to file, Last core frame statistics");
        }



        menu_add_item_menu_separator(array_menu_cpu_settings);
        menu_add_item_menu_es_avanzado(array_menu_cpu_settings);

        menu_add_item_menu_en_es_ca(array_menu_cpu_settings,MENU_OPCION_NORMAL,NULL,NULL,
            "Pause CPU","Pausar CPU","Pause CPU");
        menu_add_item_menu_prefijo_format(array_menu_cpu_settings,"[%c] ",(paused_cpu_emulation.v ? 'X' : ' ' ));
        menu_add_item_menu_opcion_conmuta(array_menu_cpu_settings,&paused_cpu_emulation);
        menu_add_item_menu_es_avanzado(array_menu_cpu_settings);
        menu_add_item_menu_tooltip(array_menu_cpu_settings,"When paused, CPU only runs NOP");
        menu_add_item_menu_ayuda(array_menu_cpu_settings,"When paused, CPU only runs NOP");


        menu_add_item_menu_separator(array_menu_cpu_settings);



        menu_add_ESC_item(array_menu_cpu_settings);

        retorno_menu=menu_dibuja_menu(&cpu_settings_opcion_seleccionada,&item_seleccionado,array_menu_cpu_settings,
            "CPU Settings","Opciones CPU","Opcions CPU" );


        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                //llamamos por valor de funcion
                if (item_seleccionado.menu_funcion!=NULL) {
                        //printf ("actuamos por funcion\n");
                        item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);



}




void menu_setting_filesel_no_show_dirs(MENU_ITEM_PARAMETERS)
{
    menu_filesel_hide_dirs.v ^=1;
}

void menu_setting_filesel_no_show_size(MENU_ITEM_PARAMETERS)
{
    menu_filesel_hide_size.v ^=1;
}

void menu_setting_filesel_previews(MENU_ITEM_PARAMETERS)
{
    menu_filesel_show_previews.v ^=1;
}

void menu_setting_fileviewer_hex(MENU_ITEM_PARAMETERS)
{
    menu_file_viewer_always_hex.v ^=1;
}

void menu_setting_filesel_allow_delete_folders(MENU_ITEM_PARAMETERS)
{
    menu_filesel_utils_allow_folder_delete.v ^=1;
}

void menu_setting_filesel_previews_reduce(MENU_ITEM_PARAMETERS)
{
    menu_filesel_show_previews_reduce.v ^=1;
}

void menu_setting_filesel_previews_on_zxdesktop(MENU_ITEM_PARAMETERS)
{
    menu_filesel_show_previews_on_zxdesktop.v ^=1;
}

void menu_fileselector_settings(MENU_ITEM_PARAMETERS)
{
    menu_item *array_menu_common;
    menu_item item_seleccionado;
    int retorno_menu;
    do {

        menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_no_show_dirs,NULL,
            "Show ~~directories","Mostrar ~~directorios","Veure ~~directoris");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_hide_dirs.v==0 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'d');
        menu_add_item_menu_tooltip(array_menu_common,"Hide directories from file browser menus");
        menu_add_item_menu_ayuda(array_menu_common,"Hide directories from file browser menus. "
                                "Useful on demo environments and you don't want the user to be able to navigate the filesystem");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_no_show_size,NULL,
            "Show file ~~size","Mostrar e~~spacio archivos","Veure e~~spai arxius");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_hide_size.v==0 ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'s');
        menu_add_item_menu_tooltip(array_menu_common,"Hide file size from file selector menus");
        menu_add_item_menu_ayuda(array_menu_common,"Hide file size from file browser menus");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_previews,NULL,
            "Show file ~~previews","Mostrar ~~previews archivos","Veure ~~previews arxius");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_show_previews.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'p');
        menu_add_item_menu_tooltip(array_menu_common,"Show file previews in the file selector");
        menu_add_item_menu_ayuda(array_menu_common,"Show file previews for .scr, .tap, .tzx, etc...\n"
                            "Note that the fileselector window must be big enough to hold that preview, if not, it will not be shown");

        if (menu_filesel_show_previews.v) {
            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_previews_reduce,NULL,
                "Red~~uce previews to half size","Red~~ucir previews a la mitad","Red~~uir previews a la meitat");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_show_previews_reduce.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_common,'u');
            menu_add_item_menu_tooltip(array_menu_common,"Reduce previews to half size instead of full size");
            menu_add_item_menu_ayuda(array_menu_common,"Reduce previews to half size instead of full size");

            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_previews_on_zxdesktop,NULL,
                "Show previews also on DAVID Des~~ktop","Mostrar previews también en DAVID Des~~ktop","Mostrar previews també al DAVID Des~~ktop");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_show_previews_on_zxdesktop.v ? 'X' : ' ') );
            menu_add_item_menu_shortcut(array_menu_common,'k');
            menu_add_item_menu_tooltip(array_menu_common,"Show previews also on DAVID Desktop");
            menu_add_item_menu_ayuda(array_menu_common,"Show previews also on DAVID Desktop");
        }

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_fileviewer_hex,NULL,
            "~~Hexadecimal file viewer","Visor archivos ~~Hexadecimal","Visor arxius ~~Hexadecimal");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_file_viewer_always_hex.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'h');
        menu_add_item_menu_tooltip(array_menu_common,"File viewer always shows file contents in hexadecimal+ascii");
        menu_add_item_menu_ayuda(array_menu_common,"File viewer always shows file contents in hexadecimal+ascii");

        menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_setting_filesel_allow_delete_folders,NULL,
            "Allow fold~~ers delete","Permitir borrar dir~~ectorios","Permetre esborrar dir~~ectoris");
        menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(menu_filesel_utils_allow_folder_delete.v ? 'X' : ' ') );
        menu_add_item_menu_shortcut(array_menu_common,'e');
        menu_add_item_menu_tooltip(array_menu_common,"Allows deleting folders on the file utilities browser. Enable it AT YOUR OWN RISK");
        menu_add_item_menu_ayuda(array_menu_common,"Allows deleting folders on the file utilities browser. Enable it AT YOUR OWN RISK");



        menu_add_item_menu_separator(array_menu_common);

        menu_add_ESC_item(array_menu_common);

        retorno_menu=menu_dibuja_menu(&fileselector_settings_opcion_seleccionada,&item_seleccionado,array_menu_common,
            "File Browser Settings","Opciones Navegador de ficheros","Opcions Navegador de fitxers");

        if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
            //llamamos por valor de funcion
            if (item_seleccionado.menu_funcion!=NULL) {
                //printf ("actuamos por funcion\n");
                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

            }
        }

    } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);

}




void menu_settings_enable_statistics(MENU_ITEM_PARAMETERS)
{
    if (stats_enabled.v) stats_disable();
    else stats_enable();
}

void menu_settings_enable_check_updates(MENU_ITEM_PARAMETERS)
{
    stats_check_updates_enabled.v ^=1;
}

void menu_settings_enable_check_yesterday_users(MENU_ITEM_PARAMETERS)
{
    stats_check_yesterday_users_enabled.v ^=1;
}

void menu_settings_statistics(MENU_ITEM_PARAMETERS)
{
        //Dado que es una variable local, siempre podemos usar este nombre array_menu_common
        menu_item *array_menu_common;
        menu_item item_seleccionado;
        int retorno_menu;
        do {

            menu_add_item_menu_en_es_ca_inicial(&array_menu_common,MENU_OPCION_NORMAL,menu_settings_enable_check_updates,NULL,
                "Check updates","Comprobar actualizaciones","Comprovar actualitzacions");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(stats_check_updates_enabled.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_common,"Check ZEsarUX updates");
            menu_add_item_menu_ayuda(array_menu_common,"Check ZEsarUX updates");


            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_enable_check_yesterday_users,NULL,
                "Check yesterday users","Comprobar usuarios de ayer","Comprovar usuaris d'ahir");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(stats_check_yesterday_users_enabled.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_common,"Retrieve ZEsarUX yesterday users");
            menu_add_item_menu_ayuda(array_menu_common,"Retrieve ZEsarUX yesterday users");



            menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_NORMAL,menu_settings_enable_statistics,NULL,
                "Send Statistics","Enviar estadísticas","Enviar estadístiques");
            menu_add_item_menu_prefijo_format(array_menu_common,"[%c] ",(stats_enabled.v ? 'X' : ' ') );
            menu_add_item_menu_tooltip(array_menu_common,"Send anonymous statistics to a remote server, every time ZEsarUX starts");
            menu_add_item_menu_ayuda(array_menu_common,"Send anonymous statistics to a remote server, every time ZEsarUX starts");

            if (stats_enabled.v) {
                menu_add_item_menu_en_es_ca(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,
                    "The following data is sent:","Se envían los siguientes datos:","S'envien les següents dades:");

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Public IP address");

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    UUID: %s",stats_uuid);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Running System Release:");
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"     %s",os_release_name);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Running Machine Hardware Name: %s",running_machine_hardware_name);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Compilation System: %s",COMPILATION_SYSTEM);
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Compilation System Release:");
                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"     %s",COMPILATION_SYSTEM_RELEASE);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Compilation Machine Hardware Name: %s",COMPILATION_MACHINE_HARDWARE_NAME);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Total usage time: %d",stats_get_current_total_minutes_use() );

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Speccy queries: %d",stats_total_speccy_browser_queries);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    ZX81 queries: %d",stats_total_zx81_browser_queries);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Emulator version: %s",EMULATOR_VERSION);

                menu_add_item_menu_format(array_menu_common,MENU_OPCION_SEPARADOR,NULL,NULL,"    Build Number: %s",BUILDNUMBER);


            }



            menu_add_item_menu_separator(array_menu_common);

            menu_add_ESC_item(array_menu_common);

            retorno_menu=menu_dibuja_menu(&settings_statistics_opcion_seleccionada,&item_seleccionado,array_menu_common,
                "Statistics Settings","Opciones Estadísticas","Opcions Estadístiques" );


                if ((item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu>=0) {
                        //llamamos por valor de funcion
                        if (item_seleccionado.menu_funcion!=NULL) {
                                //printf ("actuamos por funcion\n");
                                item_seleccionado.menu_funcion(item_seleccionado.valor_opcion);

                        }
                }

        } while ( (item_seleccionado.tipo_opcion&MENU_OPCION_ESC)==0 && retorno_menu!=MENU_RETORNO_ESC && !salir_todos_menus);




}
