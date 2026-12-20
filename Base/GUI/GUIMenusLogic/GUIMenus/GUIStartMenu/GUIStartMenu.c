#include "GUIStartMenu.h"

void gui_menu_create_start(GUI_MAIN* gui_main)
{
    
    ////НАЗВАНИЕ
    GUIBox* name_box = gui_obj_create_box(gui_main->gui_data,
    (Vector2){3,2},(Vector2){37,7},
    DARKBLUE);
    gui_vobj_append(gui_main->gui_data,name_box,BOX,MODE_START,FIRST);

    char* name_txt=gui_misc_get_txt("King Arthur's Cave");
    GUIText* name_text = gui_obj_create_text(gui_main->gui_data,name_txt,
    (Vector2){3,2},(Vector2){37,7},60,GOLD);
    gui_vobj_append(gui_main->gui_data,name_text,TEXT,MODE_START,SECOND);

    //// КНОПКА СТАРТ
    char* play_txt=gui_misc_get_txt("Play");
    GUIButton* start_btn = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,8},(Vector2){26,10},
    play_txt,gui_btn_start,gui_main,RED,50);
    gui_vobj_append(gui_main->gui_data,start_btn,BUTTON,MODE_START,FIRST);

    //// КНОПКА НАСТРОЙКИ
    char* txt_settings=gui_misc_get_txt("Settings");
    GUIButton* btn_settings = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,11},(Vector2){26,13},
    txt_settings,NULL,NULL,RED,50);
    gui_vobj_append(gui_main->gui_data,btn_settings,BUTTON,MODE_START,FIRST);

    //// КНОПКА ВЫХОД
    char* txt_exit=gui_misc_get_txt("Exit");
    GUIButton* btn_exit = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,14},(Vector2){26,16},
    txt_exit,gui_btn_exit,gui_main,RED,50);
    gui_vobj_append(gui_main->gui_data,btn_exit,BUTTON,MODE_START,FIRST);

    //// ИНФОРМАЦИОННАЯ ВСТАВКА
    GUIBox* box_info = gui_obj_create_box(gui_main->gui_data,
    (Vector2){3,17},(Vector2){37,19},
    DARKBLUE);
    gui_vobj_append(gui_main->gui_data,box_info,BOX,MODE_START,FIRST);

    char* txt_info=gui_misc_get_txt("Made by Timofey Goman for an exam project in the 3rd semester at NSU");
    GUIText* text_info = gui_obj_create_text(gui_main->gui_data,txt_info,
    (Vector2){3,17},(Vector2){37,19},19,GOLD);
    gui_vobj_append(gui_main->gui_data,text_info,TEXT,MODE_START,SECOND);



    
}

void gui_btn_start(void* gui_main_)
{
    GUI_MAIN* gui_main=(GUI_MAIN*)gui_main_;
    gui_main->gui_data->current_menu=MODE_GAME;
}
void gui_btn_exit(void* gui_main_)
{
    
    GUI_MAIN* gui_main=(GUI_MAIN*)gui_main_;
    gui_main->gui_data->current_menu=MODE_EXIT; 
}