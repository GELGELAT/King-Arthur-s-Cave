#ifndef GUIInitializationLogic_H
#define GUIInitializationLogic_H
#include "gui_struct.h"
#include "GUICreate.h"
#include "structurs.h"

void gui_start_menu_init(GUI_MAIN *gui_main);

void GUI_START_INIT(GUI_MAIN *gui_main);

void GUI_GAME_INIT(GUI_MAIN *gui_main, GAME_MAIN *game_main);

void gui_game_menu_init(GUI_MAIN *gui_main, GAME_MAIN *game_main);

#endif

