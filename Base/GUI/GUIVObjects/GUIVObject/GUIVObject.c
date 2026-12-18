#include "GUIVObject.h"



void gui_draw_object(void* GUI_main_obj_)
{
    GUI_main_obj* obj = (GUI_main_obj*)GUI_main_obj_;
    if(obj->obj_type==TEXT)
    {

    }
    else if (obj->obj_type==BUTTON)
    {
        gui_draw_button(obj->object);
    }
    else if (obj->obj_type==BOX)
    {
        gui_draw_box(obj->object);
    }
    else if (obj->obj_type==GUI_ANIMATION)
    {
        /* code */
    }
    
}