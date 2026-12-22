#include "GUICreateAPI.h"
 #include "GameMainStruct.h"

#include <stdlib.h>
#include <stdbool.h>
#include "LlistAPI.h"
#include "LlistStruct.h"
#include "AllocatorAPI.h"


GUI_MAIN* gui_create_gui_main(int division_factor_col,int division_factor_raw)
{
    Allocator* alloc = create_alloc(24);
    GUI_MAIN* gui_main=alloc_alloc(alloc,sizeof(GUI_MAIN));
    gui_main->alloc=alloc;
    gui_main->gui_anim=gui_create_gui_anim();
    gui_main->gui_data=gui_create_gui_data( division_factor_col, division_factor_raw);
    return gui_main;
}
GUI_ANIM* gui_create_gui_anim()
{
    Allocator* alloc = create_alloc(1024);
    GUI_ANIM* gui_anim = alloc_alloc(alloc,sizeof(GUI_ANIM));
    gui_anim->alloc=alloc;
    gui_anim->current_menu=MENU_GEN;
    gui_anim->rendering_levels =alloc_alloc(alloc,sizeof(RenderingLevels));
    gui_anim->rendering_levels->current_canvas_map= alloc_alloc(alloc,sizeof(LlistManager*)*RENDERING_LEVEL_AMOUNT);
    for (size_t i = 0; i < RENDERING_LEVEL_AMOUNT; i++)
    {
        gui_anim->rendering_levels->current_canvas_map[i]=llist_manager_create();
    }
    gui_anim->fn=NULL;
    gui_anim->ctx=NULL;
    return gui_anim;
}
GUI_DATA* gui_create_gui_data(int division_factor_col,int division_factor_raw )
{
    Allocator* alloc = create_alloc(1024*1024);
    GUI_DATA* gui_data = alloc_alloc(alloc,sizeof(GUI_DATA));
    gui_data->alloc=alloc;
    gui_data->current_menu=MENU_GEN;
    gui_data->obj_maps=gui_create_obj_maps(alloc);
    gui_data->obj_maps->objects_map=llist_manager_create();
    gui_data->screen_info=gui_create_screen_info(alloc,division_factor_col,division_factor_raw);
    gui_data->menus_info=alloc_alloc(alloc,sizeof(MenusInfo ));
    gui_data->menus_info->is_menu_init = alloc_alloc(alloc,sizeof(bool)*MENU_AMOUNT);
    for (size_t i = 0; i < MENU_AMOUNT; i++)
    {
        gui_data->menus_info->is_menu_init[i]=false;
    }
    
    return gui_data;
}
ScreenInfo* gui_create_screen_info(Allocator* alloc,int division_factor_col,int division_factor_raw )
{
    ScreenInfo* screen_info = alloc_alloc(alloc,sizeof(ScreenInfo));
    screen_info->cell_size = alloc_alloc(alloc,sizeof(CellsSize));
    screen_info->screen_size = alloc_alloc(alloc,sizeof(ScreenSize));
    screen_info->div_factor=alloc_alloc(alloc,sizeof(DivFactor));
    screen_info->div_factor->col=division_factor_col;
    screen_info->div_factor->raw=division_factor_raw;
    return screen_info;
}
ObjMaps* gui_create_obj_maps(Allocator* alloc)
{
    ObjMaps* obj_maps = alloc_alloc(alloc,sizeof(ObjMaps));
    obj_maps->objects_map = alloc_alloc(alloc,sizeof(LlistManager));
    return obj_maps;
}
