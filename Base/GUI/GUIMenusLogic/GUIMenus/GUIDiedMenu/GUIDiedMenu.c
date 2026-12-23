#include "GUIDiedMenuAPI.h"
 
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIBoxAPI.h"
#include <stddef.h>
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"
#include "GUIPauseMenuAPI.h"
#include "PlayerStruct.h"
#include <stdint.h>
#include <stdlib.h>
#include "GUITextStruct.h"
#include "GUIButtonStruct.h"
#include "GUIGameMenuAPI.h"
void gui_menu_create_died_menu(MAIN* main)
{

    GUI_MAIN*gui_main=main->gui_main;
    ////ЗАТЕМНЕНИЕ ЭКРАНА
    GUIBox* darker_box = gui_obj_create_box(main,
    (Vector2){0,0},(Vector2){40,20},
    (Color){0,0,0,60});
    gui_vobj_append(main,darker_box,BOX,MENU_DIED,RENDERING_LEVEL_ZERO);
    ////СООБЩЕНИЕ СМЕРТИ
    GUIBox* name_box = gui_obj_create_box(main,
    (Vector2){3,2},(Vector2){37,7},
    DARKBLUE);
    gui_vobj_append(main,name_box,BOX,MENU_DIED,RENDERING_LEVEL_FIRST);

    char* name_txt=gui_misc_get_txt("YOU DIED");
    GUIText* name_text = gui_obj_create_text(main,name_txt,
    (Vector2){3,2},(Vector2){37,7}
    ,100,GOLD);
    gui_vobj_append(main,name_text,TEXT,MENU_DIED,RENDERING_LEVEL_SECOND);

    //// КНОПКА СТАТИСТИКА
    char* STAT_txt=gui_misc_get_txt("0");
    GUIButton* player_STAT = gui_obj_create_button(main,
    (Vector2){14,8},(Vector2){26,10},
    STAT_txt,gui_btn_dinamic_txt,NULL,RED,50);
    player_STAT->btn_info->btn_click->dinamic_txt=true;
    player_STAT->btn_info->dinamic_txt=&main->game_main->game_data->player->player_stats->player_coins->coins;
    player_STAT->ctx=player_STAT;
    gui_vobj_append(main,player_STAT,BUTTON,MENU_DIED,RENDERING_LEVEL_FIRST);




    //// КНОПКА ВЫХОД В ГЛАВНОЕ МЕНЮ
    char* txt_exit=gui_misc_get_txt("Exit to menu");
    GUIButton* btn_exit = gui_obj_create_button(main,
    
    (Vector2){14,11},(Vector2){26,13},
    txt_exit,gui_btn_open_start_menu,main,RED,FULL_BUTTON);
    gui_vobj_append(main,btn_exit,BUTTON,MENU_DIED,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_DIED]=true;

}

