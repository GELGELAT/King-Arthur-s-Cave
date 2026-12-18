#include "GUIBox.h"



void gui_draw_box_another_color(GUIBox* box,Color color)
{
    DrawRectangleRec(box->rect, color);

}
void gui_draw_box(void* box_)
{
    GUIBox* box = (GUIBox*)box_;
    DrawRectangleRec(box->rect, box->color);

}