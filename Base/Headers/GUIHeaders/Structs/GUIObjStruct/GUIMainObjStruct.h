#ifndef GUI_MAIN_OBJ_STRUCT_H
#define GUI_MAIN_OBJ_STRUCT_H

#include "GUIEnumType.h"
#include "AllocatorType.h"
typedef struct gui_main_obj
{
    GUI_MENU_TYPE menu_type;
    RENDERING_LEVEL_IN_GUI render_level;
    GUI_OBJ_TYPE obj_type;
    void* object;
    Allocator* alloc;
}gui_main_obj;

#endif