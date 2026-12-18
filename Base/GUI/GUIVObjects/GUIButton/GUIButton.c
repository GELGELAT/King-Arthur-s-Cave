#include "GUIButton.h"





void gui_update_button(void *btn_) 
{
    GUIButton* btn = (GUIButton*)btn_;
    Vector2 mouse_pos = GetMousePosition();
    btn->btn_info->btn_click->hovered = CheckCollisionPointRec(mouse_pos, btn->btn_box->rect);
    btn->btn_info->btn_click->pressed = btn->btn_info->btn_click->hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    btn->btn_info->btn_click->clicked = btn->btn_info->btn_click->hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
void gui_draw_button(void *btn_) 
{
    GUIButton* btn = (GUIButton*)btn_;
    Color cur_color = btn->btn_box->color;
    if(btn->btn_info->btn_click->hovered)
    {
        cur_color=btn->btn_info->btn_color->hovered_color;
    }
    else if (btn->btn_info->btn_click->pressed)
    {
        cur_color=btn->btn_info->btn_color->pressed_color;
    }
    else if (btn->btn_info->btn_click->clicked)
    {
        cur_color=btn->btn_info->btn_color->clicked_color;
    }
    
    gui_draw_box_another_color(btn->btn_box,cur_color);
    /*
    int tw = MeasureText(b->label, 20);
    DrawText(b->label,
             b->rect.x + (b->rect.width - tw) / 2,
             b->rect.y + (b->rect.height - 20) / 2,
             20, BLACK);
    */
}