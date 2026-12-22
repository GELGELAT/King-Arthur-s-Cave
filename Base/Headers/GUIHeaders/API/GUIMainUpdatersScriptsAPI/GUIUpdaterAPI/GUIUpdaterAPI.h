#ifndef GUI_UPDATER_API_H
#define GUI_UPDATER_API_H

#include "GUIMainType.h"
 #include "GameMainTypes.h"

void GUI_UPDATE(MAIN* main);



void gui_menu_objects_updater(MAIN* main);

void gui_menu_object_update(void *obj_, void*main_,void*ctx_);

#endif

