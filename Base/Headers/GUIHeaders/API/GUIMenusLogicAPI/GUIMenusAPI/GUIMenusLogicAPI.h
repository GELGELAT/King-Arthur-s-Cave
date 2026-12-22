#ifndef GUIMenusLogic_H
#define GUIMenusLogic_H
#include "GameMainTypes.h"
#include "GUIMainType.h"
#include "GUIEnumType.h"
#include <stdbool.h>

void gui_menu_open(MAIN* main,GUI_MENU_TYPE menu_opening,bool is_delete_previous,SYSTEM_MODE sys_mode);

void gui_menu_create(MAIN *main, GUI_MENU_TYPE menu);

bool gui_menu_is_init(MAIN* main, GUI_MENU_TYPE menu);

void gui_menu_manager(MAIN* main, GUI_MENU_TYPE menu_opening, bool is_delete);


bool gui_menu_manager_match(void *obj_, void *main_);

void gui_menu_manager_activate(void *obj_, void *main_, void *ctx_);


#endif

