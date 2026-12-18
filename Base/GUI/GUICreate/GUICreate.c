#include "GUICreate.h"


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
    gui_anim->current_menu=START;
    gui_anim->rendering_levels =alloc_alloc(alloc,sizeof(RenderingLevels));
    gui_anim->rendering_levels->current_canvas_map= alloc_alloc(alloc,sizeof(LlistManager*)*3);
    gui_anim->rendering_levels->current_canvas_map[0]=llist_manager_create();
    gui_anim->rendering_levels->current_canvas_map[1]=llist_manager_create();
    gui_anim->rendering_levels->current_canvas_map[2]=llist_manager_create();
    return gui_anim;
}
GUI_DATA* gui_create_gui_data(int division_factor_col,int division_factor_raw )
{
    Allocator* alloc = create_alloc(1024);
    GUI_DATA* gui_data = alloc_alloc(alloc,sizeof(GUI_DATA));
    gui_data->alloc=alloc;
    gui_data->obj_maps=gui_create_obj_maps(alloc);
    gui_data->screen_info=gui_create_screen_info(alloc,division_factor_col,division_factor_raw);
    return gui_data;
}
ScreenInfo* gui_create_screen_info(Allocator* alloc,int division_factor_col,int division_factor_raw )
{
    ScreenInfo* screen_info = alloc_alloc(alloc,sizeof(ScreenInfo));
    screen_info->cell_size = alloc_alloc(alloc,sizeof(CellsSize));
    screen_info->screen_size = alloc_alloc(alloc,sizeof(ScreenSize));
    screen_info->screen_size->screen_height=GetScreenHeight();
    screen_info->screen_size->screen_width=GetScreenWidth();
    screen_info->cell_size->cell_width = (float)screen_info->screen_size->screen_width/division_factor_col;
    screen_info->cell_size->cell_height = (float)screen_info->screen_size->screen_height/division_factor_raw;
    return screen_info;
}
ObjMaps* gui_create_obj_maps(Allocator* alloc)
{
    ObjMaps* obj_maps = alloc_alloc(alloc,sizeof(ObjMaps));
    obj_maps->objects_map = alloc_alloc(alloc,sizeof(LlistManager));
    return obj_maps;
}
