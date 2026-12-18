#ifndef GUI_STRUCT_H
#define GUI_STRUCT_H

#include "gui_data_struct.h"
#include "gui_anim_struct.h"


typedef struct GUI_MAIN
{
    GUI_ANIM* gui_anim;
    GUI_DATA* gui_data;
    Allocator* alloc;
}GUI_MAIN;


#endif