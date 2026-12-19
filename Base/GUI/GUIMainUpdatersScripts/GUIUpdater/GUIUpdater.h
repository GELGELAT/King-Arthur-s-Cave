#ifndef GUIUpdater_H
#define GUIUpdater_H
#include "gui_struct.h"
#include "GUIVObjectsLogic.h"

void gui_update(GUI_DATA *gui_data, GUI_ANIM *gui_anim);
void gui_menu_manager(GUI_DATA *gui_data, GUI_ANIM *gui_anim);

bool gui_menu_manager_match_deleter(void *obj_);


bool gui_menu_manager_match(void *llist_, void *gui_data_);

void gui_menu_manager_activate(void *llist_, void *gui_data_, void *gui_anim_);

void gui_menu_objects_updater(GUI_DATA *gui_data, GUI_ANIM *gui_anim);

void gui_menu_object_update(void *obj_, void *gui_data_, void *gui_anim_);

#endif

