#include "GUIGameMenu.h"
#include "structurs.h"

void gui_menu_create_game(GUI_MAIN* gui_main,GAME_MAIN* game_main)
{
    char* play_txt=gui_misc_get_txt(" ");
    GUIButton* btn_make_pause = gui_obj_create_button(gui_main->gui_data,
    (Vector2){37,1},(Vector2){39,3},
    play_txt,NULL,NULL,DARKGRAY,50);
    gui_vobj_append(gui_main->gui_data,btn_make_pause,BUTTON,MODE_GAME,FIRST);
}