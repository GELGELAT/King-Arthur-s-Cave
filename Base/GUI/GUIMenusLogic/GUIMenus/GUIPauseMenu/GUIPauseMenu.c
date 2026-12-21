#include "GUIPauseMenuAPI.h"
#include "GUIMainStruct.h"
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIBoxAPI.h"
#include <stddef.h>
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"


void gui_menu_create_pause(MAIN* main)
{
    GUI_MAIN*gui_main=main->gui_main;
    ////ПАУЗА
    GUIBox* name_box = gui_obj_create_box(gui_main->gui_data,
    (Vector2){3,2},(Vector2){37,7},
    DARKBLUE);
    gui_vobj_append(gui_main->gui_data,name_box,BOX,MENU_PAUSE,RENDERING_LEVEL_FIRST);

    char* name_txt=gui_misc_get_txt("PAUSE");
    GUIText* name_text = gui_obj_create_text(gui_main->gui_data,name_txt,
    (Vector2){3,2},(Vector2){37,7},100,GOLD);
    gui_vobj_append(gui_main->gui_data,name_text,TEXT,MENU_PAUSE,RENDERING_LEVEL_SECOND);

    //// КНОПКА ПРОДОЛЖЕНИЯ
    char* play_txt=gui_misc_get_txt(" Come back ");
    GUIButton* start_btn = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,8},(Vector2){26,10},
    play_txt,gui_btn_back_to_game,main,RED,FULL_BUTTON);
    gui_vobj_append(gui_main->gui_data,start_btn,BUTTON,MENU_PAUSE,RENDERING_LEVEL_FIRST);

    //// КНОПКА СТАТИСТИКА
    char* txt_settings=gui_misc_get_txt("  Stats  ");
    GUIButton* btn_settings = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,11},(Vector2){26,13},
    txt_settings,NULL,NULL,RED,FULL_BUTTON);
    gui_vobj_append(gui_main->gui_data,btn_settings,BUTTON,MENU_PAUSE,RENDERING_LEVEL_FIRST);

    //// КНОПКА ВЫХОД В ГЛАВНОЕ МЕНЮ
    char* txt_exit=gui_misc_get_txt("Exit to menu");
    GUIButton* btn_exit = gui_obj_create_button(gui_main->gui_data,
    (Vector2){14,14},(Vector2){26,16},
    txt_exit,gui_btn_open_start_menu,main,RED,FULL_BUTTON);
    gui_vobj_append(gui_main->gui_data,btn_exit,BUTTON,MENU_PAUSE,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_PAUSE]=true;


}

void gui_btn_back_to_game(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_GAME,false);
}
void gui_btn_open_start_menu(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_START,true);
    //clear_all_data_anim(main_);
}