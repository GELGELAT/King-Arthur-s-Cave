#ifndef GUI_UPDATER_API_H
#define GUI_UPDATER_API_H

#include "GUIMainType.h"

void GUI_UPDATE(GUI_MAIN *gui_main);



void gui_menu_objects_updater(GUI_DATA *gui_data, GUI_ANIM *gui_anim);

void gui_menu_object_update(void *obj_, void *gui_data_, void *gui_anim_);

#endif

