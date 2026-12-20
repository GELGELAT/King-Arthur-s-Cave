#ifndef GUIMenusLogic_H
#define GUIMenusLogic_H
#include "gui_struct.h"
#include "structurs.h"
#include "GUIVObjectsLogic.h"

#include "GUIStartMenu.h"
#include "GUIGameMenu.h"
#include "GUIPauseMenu.h"


void gui_menu_open(MAIN *main, GUI_MENU_TYPE menu_opening, bool is_delete_previous);

void gui_menu_create(MAIN *main, GUI_MENU_TYPE menu);

bool gui_menu_is_init(GUI_DATA *gui_data, GUI_MENU_TYPE menu);

void gui_menu_manager(GUI_DATA *gui_data, GUI_ANIM *gui_anim, GUI_MENU_TYPE menu_opening, bool is_delete);


bool gui_menu_manager_match(void *obj_, void *gui_data_);

void gui_menu_manager_activate(void *obj_, void *gui_data_, void *gui_anim_);


#endif

