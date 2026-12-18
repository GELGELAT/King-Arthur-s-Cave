#ifndef GUI_ANIM_STRUCT_H
#define GUI_ANIM_STRUCT_H
#include "void_linked_list.h"
#include "GUIVObject.h"
#include "Allocator.h"

typedef struct RenderingLevels
{
    LlistManager** current_canvas_map;
}RenderingLevels;
typedef struct GUI_ANIM
{
    RenderingLevels* rendering_levels;
    GUI_MENU_TYPE current_menu;
    Allocator* alloc;

}GUI_ANIM;


#endif