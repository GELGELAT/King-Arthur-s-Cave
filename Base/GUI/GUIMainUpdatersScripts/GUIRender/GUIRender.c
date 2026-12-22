#include "GUIRenderAPI.h"
 #include "GameMainStruct.h"

#include <stdlib.h>
#include "LlistAPI.h"
#include "GUIVObjectAPI.h"

void GUI_DRAW(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    GUI_MAIN*gui_main=main->gui_main;
    gui_render_canvas(main);
}

void gui_render_canvas(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager** manager=gui_anim->rendering_levels->current_canvas_map;
    for (size_t i = 0; i < 4; i++)
    {
        llist_activate(manager[i],gui_render_canvas_activate,NULL,NULL);
        //printf("%d",manager[i]->size);
    }
    
}
void gui_render_canvas_activate(void *obj_, void *ctx1, void *ctx2)
{
    gui_vobj_draw_object(obj_);
}