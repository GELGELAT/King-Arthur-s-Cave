#ifndef GUI_VOBJECT_API_H
#define GUI_VOBJECT_API_H

#include "GUIEnumType.h"
#include "GUIMainType.h"
#include "GameMainTypes.h"

#include "GUIMainObjType.h"


gui_main_obj *gui_vobj_create_gui_obj(void *obj_, GUI_OBJ_TYPE obj_type, GUI_MENU_TYPE menu_type, RENDERING_LEVEL_IN_GUI render_level);

void gui_vobj_append(MAIN* main, void *obj_, GUI_OBJ_TYPE obj_type, GUI_MENU_TYPE menu_type, RENDERING_LEVEL_IN_GUI render_level);

void gui_vobj_draw_object(void *GUI_main_obj_);

void gui_vobj_full_deleter_struct(void *GUI_main_obj_);


void gui_vobj_deleter_object(void *GUI_main_obj_);

#endif

