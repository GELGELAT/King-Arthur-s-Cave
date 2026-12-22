#include "GUIGameMenuAPI.h"
 
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"
#include "GUIButtonStruct.h"
#include "PlayerStruct.h"
#include <stdint.h>
#include <stdlib.h>
#include "GUITextStruct.h"

void gui_menu_create_game(MAIN* main)
{
    GUI_MAIN* gui_main = main->gui_main;
    char* play_txt=gui_misc_get_txt("||");
    GUIButton* btn_make_pause = gui_obj_create_button(main,
    (Vector2){37,1},(Vector2){39,3},
    play_txt,gui_btn_open_pause_menu,main,DARKGRAY,50);
    gui_vobj_append(main,btn_make_pause,BUTTON,MENU_GAME,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_GAME]=true;

    char* HP_txt=gui_misc_get_txt("100");
    GUIButton* player_HP = gui_obj_create_button(main,
    (Vector2){1,15},(Vector2){7,18},
    HP_txt,gui_btn_dinamic_txt,NULL,RED,50);
    player_HP->btn_info->btn_click->dinamic_txt=true;
    player_HP->btn_info->dinamic_txt=&main->game_main->game_data->player->player_stats->player_characteristics->heal_points;
    player_HP->ctx=player_HP;
    gui_vobj_append(main,player_HP,BUTTON,MENU_GAME,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_GAME]=true;

    char* EXP_txt=gui_misc_get_txt("0");
    GUIButton* player_EXP = gui_obj_create_button(main,
    (Vector2){9,15},(Vector2){15,18},
    EXP_txt,gui_btn_dinamic_txt,NULL,GREEN,50);
    player_EXP->btn_info->btn_click->dinamic_txt=true;
    player_EXP->btn_info->dinamic_txt=&main->game_main->game_data->player->player_stats->player_exp->experience_points;
    player_EXP->ctx=player_EXP;
    gui_vobj_append(main,player_EXP,BUTTON,MENU_GAME,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_GAME]=true;
}
void gui_btn_open_pause_menu(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_PAUSE,false,PAUSE_MODE);
}
void gui_btn_dinamic_txt(void* btn_)
{
    GUIButton* btn=(GUIButton*)btn_;
    free(btn->btn_text->text->text);
    btn->btn_text->text->text=gui_int_to_str(*(int*)(intptr_t)btn->btn_info->dinamic_txt);
}