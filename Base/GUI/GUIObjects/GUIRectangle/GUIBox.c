#include "GUIBoxAPI.h"
#include "AllocatorStruct.h"
#include "AllocatorAPI.h"
#include "GUIBoxStruct.h"
#include "GUIBoxStruct.h"
#include "GUIBoxAPI.h"
#include "GUICellsAPI.h"

GUIBox* gui_obj_create_box(GUI_DATA* gui_data,Vector2 start_rel_pos,
    Vector2 end_rel_pos,Color color)
{
    Allocator* alloc = create_alloc(sizeof(GUIBox));
    GUIBox* box = alloc_alloc(alloc,sizeof(GUIBox));
    box->alloc=alloc;
    box->color =color;
    Vector2 start_screen_pos = gui_from_rel_pos_to_screen_pos(gui_data,start_rel_pos);
    
    float start_screen_pos_x = start_screen_pos.x;
    float start_screen_pos_y = start_screen_pos.y;
    Vector2 end_screen_pos = gui_from_rel_pos_to_screen_pos(gui_data,end_rel_pos);
    float end_screen_pos_x = end_screen_pos.x;
    float end_screen_pos_y = end_screen_pos.y;

    box->rect=(Rectangle){
        start_screen_pos_x,
        start_screen_pos_y,
        end_screen_pos_x-start_screen_pos_x,
        end_screen_pos_y-start_screen_pos_y
        
    };
    return box;
}

void gui_draw_box_another_color(GUIBox* box,Color color)
{
    DrawRectangleRec(box->rect, color);

}
void gui_draw_box(void* box_)
{
    GUIBox* box = (GUIBox*)box_;
    DrawRectangleRec(box->rect, box->color);
}
void gui_deleter_box(void *box_)
{
    GUIBox* box = (GUIBox*)box_;
    destroy_allocator(box->alloc);
}