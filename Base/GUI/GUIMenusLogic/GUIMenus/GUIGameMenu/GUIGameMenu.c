#include "GUIGameMenuAPI.h"
#include "GUIMainStruct.h"
#include "GameMainStruct.h"
#include "GUIButtonAPI.h"
#include "GUITextAPI.h"
#include "GUIVObjectAPI.h"
#include "GUIMenusLogicAPI.h"

void gui_menu_create_game(MAIN* main)
{
    GUI_MAIN* gui_main = main->gui_main;
    char* play_txt=gui_misc_get_txt("||");
    GUIButton* btn_make_pause = gui_obj_create_button(gui_main->gui_data,
    (Vector2){37,1},(Vector2){39,3},
    play_txt,gui_btn_open_pause_menu,main,DARKGRAY,50);
    gui_vobj_append(gui_main->gui_data,btn_make_pause,BUTTON,MENU_GAME,RENDERING_LEVEL_FIRST);
    gui_main->gui_data->menus_info->is_menu_init[MENU_GAME]=true;

}
void gui_btn_open_pause_menu(void* main_)
{
    MAIN* main=(MAIN*)main_;
    gui_menu_open(main,MENU_PAUSE,false);
}