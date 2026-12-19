#include "GUIVObject.h"

GUI_main_obj* gui_vobj_create_gui_obj(Allocator* alloc,void* obj_,GUI_OBJ_TYPE obj_type,GUI_MENU_TYPE menu_type,RENDERING_LEVEL_IN_GUI render_level)
{
    GUI_main_obj* obj = alloc_alloc(alloc,sizeof(GUI_main_obj));
    obj->object = obj_;
    obj->menu_type =menu_type;
    obj->obj_type = obj_type;
    obj->render_level = render_level;
    return obj;
}
void gui_vobj_append(GUI_DATA*gui_data,void* obj_,GUI_OBJ_TYPE obj_type,GUI_MENU_TYPE menu_type,RENDERING_LEVEL_IN_GUI render_level)
{
    GUI_main_obj* obj=gui_vobj_create_gui_obj(gui_data->alloc,obj_,obj_type,menu_type,render_level);
    llist_append(gui_data->obj_maps->objects_map,obj);
}
void gui_vobj_draw_object(void* GUI_main_obj_)
{
    GUI_main_obj* obj = (GUI_main_obj*)GUI_main_obj_;
    if(obj->obj_type==TEXT)
    {
        gui_draw_text(obj->object);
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