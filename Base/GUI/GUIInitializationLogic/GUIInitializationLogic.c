#include "GUIInitializationLogic.h"
#include "GUIMenusLogic.h"
#include "structurs.h"
////// start
void gui_start_menu_init(GUI_MAIN *gui_main)
{
    gui_menu_create_start(gui_main);
    
}
void GUI_START_INIT(GUI_MAIN* gui_main)
{
    gui_start_menu_init(gui_main);
    gui_menu_manager(gui_main->gui_data,gui_main->gui_anim);
}
/////// game
void GUI_GAME_INIT(GUI_MAIN* gui_main,GAME_MAIN* game_main)
{
    gui_game_menu_init(gui_main,game_main);
    gui_menu_manager(gui_main->gui_data,gui_main->gui_anim);
}
void gui_game_menu_init(GUI_MAIN *gui_main,GAME_MAIN* game_main)
{
    gui_menu_create_game(gui_main,game_main);
    gui_menu_manager(gui_main->gui_data,gui_main->gui_anim);
}