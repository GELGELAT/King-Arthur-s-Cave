#include "GUIUpdater.h"

void gui_update(GUI_DATA* gui_data, GUI_ANIM* gui_anim)
{
    gui_menu_manager(gui_data,gui_anim);
    gui_menu_objects_updater(gui_data,gui_anim);
}
//соберает окно которое будет отрисовываться
void gui_menu_manager(GUI_DATA* gui_data, GUI_ANIM* gui_anim)
{
    if(gui_anim->current_menu == gui_data->current_menu)
    {
        return;
    }
    LlistManager** manager_anim = gui_anim->rendering_levels->current_canvas_map;
    LlistManager*manager_anim_ ;
    for (size_t i = 0; i < 4; i++)
    {
        manager_anim_=manager_anim[i];
        llist_check_and_delete_or_activate(manager_anim_,gui_menu_manager_match_deleter,
        NULL,NULL,NULL,NULL);
    }
    
    LlistManager* manager_data = gui_data->obj_maps->objects_map;
    llist_check_and_activate(manager_data,gui_menu_manager_match,
        gui_menu_manager_activate,gui_data,gui_anim);
    gui_anim->current_menu = gui_data->current_menu;
}
bool gui_menu_manager_match_deleter(void *obj_)
{
    return false;
}
bool gui_menu_manager_match(void *obj_, void *gui_data_)
{
    GUI_DATA*gui_data = (GUI_DATA*)gui_data_;
    GUI_main_obj* obj = (GUI_main_obj*)obj_;
    if(obj->menu_type == gui_data->current_menu)
    return true;
    return false;
}
void gui_menu_manager_activate(void *obj_, void *gui_data_, void *gui_anim_)
{
    GUI_DATA*gui_data = (GUI_DATA*)gui_data_;
    GUI_ANIM*gui_anim = (GUI_ANIM*)gui_anim_;
    GUI_main_obj* obj = (GUI_main_obj*)obj_;
    LlistManager* cur_level;
    if(obj->render_level == ZERO)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[0];
    }
    else if(obj->render_level == FIRST)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[1];
    }
    else if(obj->render_level == SECOND)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[2];
    }
    else if(obj->render_level == THIRD)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[3];
    }
    llist_append(cur_level,obj_);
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
