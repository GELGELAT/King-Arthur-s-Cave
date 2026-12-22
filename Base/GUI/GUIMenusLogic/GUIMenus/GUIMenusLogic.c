#include "GUIMenusLogicAPI.h"

#include "LlistAPI.h"
#include "LlistStruct.h"

#include "GUIVObjectAPI.h"
#include "GUIMainObjStruct.h"
#include "GUIStartMenuAPI.h"
#include "GUIGameMenuAPI.h"
#include "GUIPauseMenuAPI.h"
 
#include "GameMainStruct.h"
#include <stdlib.h>
#include "MiscScriptsAPI.h"
#include "GUIDiedMenuAPI.h"


///логика выбора текущего окна меню
void gui_menu_open(MAIN* main,GUI_MENU_TYPE menu_opening,bool is_delete_previous,SYSTEM_MODE sys_mode)
{
    main->sys_mode=sys_mode;
    if(!gui_menu_is_init(main,menu_opening))
    {
            

        gui_menu_create(main,menu_opening);
    }
    gui_menu_manager(main,menu_opening,is_delete_previous);
}
void gui_menu_create(MAIN* main,GUI_MENU_TYPE menu)
{
    if(menu == MENU_START)
    {
        gui_menu_create_start(main);
    }
    else if (menu == MENU_GAME)
    {
        gui_menu_create_game(main);
    }
    else if (menu == MENU_PAUSE)
    {
        gui_menu_create_pause(main);
    }
    else if (menu == MENU_DIED)
    {
        gui_menu_create_died_menu(main);
    }
    
}
bool gui_menu_is_init(MAIN* main,GUI_MENU_TYPE menu)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    return gui_data->menus_info->is_menu_init[menu];
}

//соберает окно которое будет отрисовываться
void gui_menu_manager(MAIN* main,GUI_MENU_TYPE menu_opening ,bool is_delete)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    GUI_MENU_TYPE new_menu = menu_opening;
    GUI_MENU_TYPE* old_menu = &gui_anim->current_menu;
    LlistManager** manager_anim = gui_anim->rendering_levels->current_canvas_map;
    ///очистка буфера отрисовщика окна
    ///если флаг да очищаем и обьекты
    //pr_int(11111);
    if(is_delete)
    { ///убрать из буфера удалить в дате
        for (size_t i = 0; i < RENDERING_LEVEL_AMOUNT; i++)
        {
            ///очистил из буфера
            llist_deleter(manager_anim[i],NULL);
        }
        ///очистили из даты
            llist_find_and_delete(gui_data->obj_maps->objects_map,
                gui_menu_manager_match,
                gui_vobj_full_deleter_struct
            ,main);
        gui_data->menus_info->is_menu_init[*old_menu]=false;
    }
    else
    { /// убрать из буфера
        for (size_t i = 0; i < RENDERING_LEVEL_AMOUNT; i++)
        {
            llist_deleter(manager_anim[i],NULL);
        }
    }
    gui_data->current_menu=new_menu;
    
    
    LlistManager* manager_data = gui_data->obj_maps->objects_map;
    llist_check_and_activate(manager_data,gui_menu_manager_match,
        gui_menu_manager_activate,main,NULL);
    gui_anim->current_menu =new_menu;

    pr_int(manager_anim[1]->size);
}


bool gui_menu_manager_match(void *obj_, void *main_)
{
        MAIN* main = (MAIN*)main_;
   GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;


    gui_main_obj* obj = (gui_main_obj*)obj_;
    if(obj->menu_type == gui_data->current_menu)
    return true;
    return false;
}
void gui_menu_manager_activate(void *obj_, void *main_, void *ctx_)
{
         MAIN* main = (MAIN*)main_;
   GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    //GUI_DATA*gui_data = (GUI_DATA*)gui_data_;
    gui_main_obj* obj = (gui_main_obj*)obj_;
    LlistManager* cur_level;
    if(obj->render_level == RENDERING_LEVEL_ZERO)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[0];
    }
    else if(obj->render_level == RENDERING_LEVEL_FIRST)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[1];
    }
    else if(obj->render_level == RENDERING_LEVEL_SECOND)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[2];
    }
    else if(obj->render_level == RENDERING_LEVEL_THIRD)
    {
        cur_level = gui_anim->rendering_levels->current_canvas_map[3];
    }
    llist_append(cur_level,obj_);
}