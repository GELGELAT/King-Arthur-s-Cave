#include "GUIUpdater.h"

void GUI_UPDATE(GUI_MAIN* gui_main)
{
    //gui_menu_manager(gui_main->gui_data,gui_main->gui_anim);
    gui_menu_objects_updater(gui_main->gui_data,gui_main->gui_anim);
}


void gui_menu_objects_updater(GUI_DATA* gui_data, GUI_ANIM* gui_anim)
{
    LlistManager** manager_anim = gui_anim->rendering_levels->current_canvas_map;
    LlistManager*manager_anim_ ;
    for (size_t i = 0; i < 4; i++)
    {
        manager_anim_=manager_anim[i];
        llist_activate(manager_anim_,gui_menu_object_update,gui_data,gui_anim);
    }
}
void gui_menu_object_update(void* obj_,void*gui_data_,void*gui_anim_)
{
    GUI_DATA*gui_data = (GUI_DATA*)gui_data_;
    GUI_ANIM*gui_anim = (GUI_ANIM*)gui_anim_;
    GUI_main_obj* obj = (GUI_main_obj*)obj_;
    if(obj->obj_type==BUTTON)
    {
        gui_update_button(obj->object);
    }
}
