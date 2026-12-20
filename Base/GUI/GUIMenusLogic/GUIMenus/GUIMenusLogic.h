#ifndef GUIMenusLogic_H
#define GUIMenusLogic_H
#include "gui_struct.h"
#include "structurs.h"
#include "GUIVObjectsLogic.h"
#include "GUIStartMenu.h"
#include "GUIGameMenu.h"

void gui_menu_manager(GUI_DATA *gui_data, GUI_ANIM *gui_anim);

bool gui_menu_manager_match_deleter(void *obj_);

bool gui_menu_manager_match(void *obj_, void *gui_data_);

void gui_menu_manager_activate(void *obj_, void *gui_data_, void *gui_anim_);


#endif

