#include "GUIRenderAPI.h"
#include "GUIMainStruct.h"
#include <stdlib.h>
#include "LlistAPI.h"
#include "GUIVObjectAPI.h"

void GUI_DRAW(GUI_MAIN *gui_main)
{
    gui_render_canvas(gui_main->gui_data,gui_main->gui_anim);
}

void gui_render_canvas(GUI_DATA*gui_data,GUI_ANIM*gui_anim)
{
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