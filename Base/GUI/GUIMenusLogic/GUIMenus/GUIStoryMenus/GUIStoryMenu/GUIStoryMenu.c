#include "GUIStoryMenuAPI.h"
 
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIBoxAPI.h"
#include <stddef.h>
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"
#include "MiscScriptsAPI.h"


void gui_menu_create_story_menu(MAIN* main)
{
    GUI_MAIN*gui_main=main->gui_main;
    ////ИСТОРИЯ
    GUIBox* name_box = gui_obj_create_box(main,
    (Vector2){3,2},(Vector2){37,7},
    DARKBLUE);
    gui_vobj_append(main,name_box,BOX,MENU_STORY,RENDERING_LEVEL_FIRST);

    char* name_txt=gui_misc_get_txt("You are a miner who has fallen underground!\nTry to make your way back to the surface.");
    GUIText* name_text = gui_obj_create_text(main,name_txt,
    (Vector2){3,2},(Vector2){37,7},35,GOLD);
    gui_vobj_append(main,name_text,TEXT,MENU_STORY,RENDERING_LEVEL_SECOND);

    //// КНОПКА ПРОДОЛЖЕНИЯ
    char* play_txt=gui_misc_get_txt("     Yes     ");
    GUIButton* start_btn = gui_obj_create_button(main,
    (Vector2){14,8},(Vector2){26,10},
    play_txt,gui_btn_join_to_game,main,RED,FULL_BUTTON);
    gui_vobj_append(main,start_btn,BUTTON,MENU_STORY,RENDERING_LEVEL_FIRST);


    gui_main->gui_data->menus_info->is_menu_init[MENU_STORY]=true;


}

void gui_btn_join_to_game(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_GAME,true,GAME_MODE);
}
