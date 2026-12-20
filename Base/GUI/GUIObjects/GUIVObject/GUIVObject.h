#ifndef GUI_VOBJECT_H
#define GUI_VOBJECT_H
#include "GUIVObjectsLogic.h"



GUI_main_obj *gui_vobj_create_gui_obj(Allocator *alloc, void *obj_, GUI_OBJ_TYPE obj_type, GUI_MENU_TYPE menu_type, RENDERING_LEVEL_IN_GUI render_level);

void gui_vobj_append(GUI_DATA *gui_data, void *obj_, GUI_OBJ_TYPE obj_type, GUI_MENU_TYPE menu_type, RENDERING_LEVEL_IN_GUI render_level);

void gui_vobj_draw_object(void *GUI_main_obj_);

#endif

