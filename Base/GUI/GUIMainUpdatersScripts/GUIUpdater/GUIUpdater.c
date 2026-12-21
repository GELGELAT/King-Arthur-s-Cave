#include "GUIUpdaterAPI.h"
#include "GUIMainStruct.h"
#include <stdlib.h>
#include "LlistAPI.h"
#include "GUIMainObjStruct.h"
#include "GUIButtonAPI.h"
#include "MiscScriptsAPI.h"

void GUI_UPDATE(GUI_MAIN* gui_main)
{
    //gui_menu_manager(gui_main->gui_data,gui_main->gui_anim);
    gui_menu_objects_updater(gui_main->gui_data,gui_main->gui_anim);
}


void gui_menu_objects_updater(GUI_DATA* gui_data, GUI_ANIM* gui_anim)
{
    LlistManager** manager_anim = gui_anim->rendering_levels->current_canvas_map;
    LlistManager*manager_anim_ ;
    for (size_t i = 0; i < RENDERING_LEVEL_AMOUNT; i++)
    {
        manager_anim_=manager_anim[i];
        llist_activate(manager_anim_,gui_menu_object_update,gui_data,gui_anim);
    }
    if(gui_anim->fn)
    {
        gui_anim->fn(gui_anim->ctx);
        gui_anim->fn=NULL;
        gui_anim->ctx=NULL;
    }
}
void gui_menu_object_update(void* obj_,void*gui_data_,void*gui_anim_)
{
    GUI_DATA*gui_data = (GUI_DATA*)gui_data_;
    GUI_ANIM*gui_anim = (GUI_ANIM*)gui_anim_;
    gui_main_obj* obj = (gui_main_obj*)obj_;
    if(obj->obj_type==BUTTON)
    {
        gui_update_button(obj->object,gui_anim_);
    }
}
