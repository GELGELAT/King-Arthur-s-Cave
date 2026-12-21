#include "GUIStartMenuAPI.h"
#include "GUIMainStruct.h"
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIBoxAPI.h"
#include <stddef.h>
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"
void gui_menu_create_start(MAIN* main)
{
    GUI_MAIN*gui_main=main->gui_main;
    ////НАЗВАНИЕ
    GUIBox* name_box = gui_obj_create_box(gui_main->gui_data,
    (Vector2){3,2},(Vector2){37,7},
    DARKBLUE);
    gui_vobj_append(gui_main->gui_data,name_box,BOX,MENU_START,RENDERING_LEVEL_FIRST);

    char* name_txt=gui_misc_get_txt("King Arthur's Cave");
    GUIText* name_text = gui_obj_create_text(gui_main->gui_data,name_txt,
    (Vector2){3,2},(Vector2){37,7},60,GOLD);
    gui_vobj_append(gui_main->gui_data,name_text,TEXT,MENU_START,RENDERING_LEVEL_SECOND);

    //// КНОПКА СТАРТ
    char* play_txt=gui_misc_get_txt("Play");
    GUIButton* start_btn = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,8},(Vector2){26,10},
    play_txt,gui_btn_open_game,main,RED,50);
    gui_vobj_append(gui_main->gui_data,start_btn,BUTTON,MENU_START,RENDERING_LEVEL_FIRST);

    //// КНОПКА НАСТРОЙКИ
    char* txt_settings=gui_misc_get_txt("Settings");
    GUIButton* btn_settings = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,11},(Vector2){26,13},
    txt_settings,gui_btn_sex_game,NULL,RED,50);
    gui_vobj_append(gui_main->gui_data,btn_settings,BUTTON,MENU_START,RENDERING_LEVEL_FIRST);

    //// КНОПКА ВЫХОД
    char* txt_exit=gui_misc_get_txt("Exit");
    GUIButton* btn_exit = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,14},(Vector2){26,16},
    txt_exit,gui_btn_exit,main,RED,50);
    gui_vobj_append(gui_main->gui_data,btn_exit,BUTTON,MENU_START,RENDERING_LEVEL_FIRST);

    //// ИНФОРМАЦИОННАЯ ВСТАВКА
    GUIBox* box_info = gui_obj_create_box(gui_main->gui_data,
    (Vector2){3,17},(Vector2){37,19},
    DARKBLUE);
    gui_vobj_append(gui_main->gui_data,box_info,BOX,MENU_START,RENDERING_LEVEL_FIRST);

    char* txt_info=gui_misc_get_txt("Made by Timofey Goman for an exam project in the 3rd semester at NSU");
    GUIText* text_info = gui_obj_create_text(gui_main->gui_data,txt_info,
    (Vector2){3,17},(Vector2){37,19},19,GOLD);
    gui_vobj_append(gui_main->gui_data,text_info,TEXT,MENU_START,RENDERING_LEVEL_SECOND);
    gui_main->gui_data->menus_info->is_menu_init[MENU_START]=true;


    
}
void gui_btn_sex_game(void* main_)
{
    //pr_float(123);
}
void gui_btn_open_game(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_GAME,true);
}
void gui_btn_exit(void* main_)
{
    MAIN* main=(MAIN*)main_;
    main->gui_main->gui_data->current_menu=MENU_EXIT; 
}