#ifndef GUI_CREATE_API_H
#define GUI_CREATE_API_H

#include "GUIMainType.h"
#include "AllocatorType.h"


GUI_MAIN *gui_create_gui_main(int division_factor_col, int division_factor_raw);

GUI_ANIM *gui_create_gui_anim();

GUI_DATA *gui_create_gui_data(int division_factor_col, int division_factor_raw);

ScreenInfo *gui_create_screen_info(Allocator *alloc, int division_factor_col, int division_factor_raw);

ObjMaps *gui_create_obj_maps(Allocator *alloc);

#endif

