#include "GUIVObjectAPI.h"
#include "AllocatorStruct.h"
#include "AllocatorAPI.h"
#include "GUIMainObjType.h"
#include "GUIMainObjStruct.h"
 
#include "LlistAPI.h"
#include "GUITextAPI.h"
#include "GUIButtonAPI.h"
#include "GUIBoxAPI.h"
#include "GameMainStruct.h"

gui_main_obj* gui_vobj_create_gui_obj(void* obj_,GUI_OBJ_TYPE obj_type,GUI_MENU_TYPE menu_type,RENDERING_LEVEL_IN_GUI render_level)
{
    Allocator* alloc = create_alloc(sizeof(gui_main_obj));
    gui_main_obj* obj = alloc_alloc(alloc,sizeof(gui_main_obj));
    obj->alloc=alloc;
    obj->object = obj_;
    obj->menu_type =menu_type;
    obj->obj_type = obj_type;
    obj->render_level = render_level;
    return obj;
}
void gui_vobj_append(MAIN* main,void* obj_,GUI_OBJ_TYPE obj_type,GUI_MENU_TYPE menu_type,RENDERING_LEVEL_IN_GUI render_level)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    gui_main_obj* obj=gui_vobj_create_gui_obj(obj_,obj_type,menu_type,render_level);
    llist_append(gui_data->obj_maps->objects_map,obj);
}
void gui_vobj_draw_object(void* GUI_main_obj_)
{
    gui_main_obj* obj = (gui_main_obj*)GUI_main_obj_;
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
void gui_vobj_full_deleter_struct(void* GUI_main_obj_)
{
    gui_main_obj* obj = (gui_main_obj*)GUI_main_obj_;
    if(obj->obj_type==TEXT)
    {
        gui_deleter_text(obj->object);
    }
    else if (obj->obj_type==BUTTON)
    {
        gui_deleter_button(obj->object);
    }
    else if (obj->obj_type==BOX)
    {
        gui_deleter_box(obj->object);
    }
    else if (obj->obj_type==GUI_ANIMATION)
    {
        /* code */
    }
    destroy_allocator(obj->alloc);
}
void gui_vobj_deleter_object(void* GUI_main_obj_)
{
        printf("aaaaaaaaaaaa");

    gui_main_obj* obj = (gui_main_obj*)GUI_main_obj_;
    destroy_allocator(obj->alloc);
}