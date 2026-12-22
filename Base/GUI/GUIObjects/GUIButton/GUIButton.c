#include "GUIButtonAPI.h"
#include "AllocatorStruct.h"
#include "AllocatorAPI.h"
#include "GUIButtonStruct.h"
#include "GUIEnumType.h"
#include "GUITextStruct.h"
#include "GUIBoxStruct.h"
#include "GUIBoxAPI.h"
#include "GUITextAPI.h"
 #include "GameMainStruct.h"


GUIButton* gui_obj_create_button(MAIN* main, 
    Vector2 start_rel_pos, Vector2 end_rel_pos,
    char* text,
    void (*fn)(void* ctx),
    void* ctx,
    Color color,
    int font_size )
{
    Allocator* alloc = create_alloc(sizeof(GUIButton)+sizeof(ButtonInfo)+sizeof(ButtonClickInfo)+
    sizeof(ButtonColorInfo)+sizeof(ButtonText));
    GUIButton* btn = alloc_alloc(alloc,sizeof(GUIButton));
    btn->alloc=alloc;
    btn->btn_info = alloc_alloc(alloc,sizeof(ButtonInfo ));
    btn->btn_info->btn_click=alloc_alloc(alloc,sizeof(ButtonClickInfo ));
    btn->btn_info->btn_click->clicked=false;
    btn->btn_info->btn_click->hovered=false;
    btn->btn_info->btn_color=alloc_alloc(alloc,sizeof(ButtonColorInfo ));
    Color clicked_color=ColorBrightness(color,-0.4);
    Color hovered_color =ColorBrightness(color,-0.2);
    btn->btn_info->btn_color->clicked_color=clicked_color;
    btn->btn_info->btn_color->hovered_color=hovered_color;
    btn->btn_box= gui_obj_create_box(main,start_rel_pos,end_rel_pos,color);
    btn->fn=fn;
    btn->btn_text=alloc_alloc(alloc,sizeof(ButtonText  ));
    
    btn->btn_text->text=gui_obj_create_text(main,text,start_rel_pos,end_rel_pos,font_size,BLACK);
    if(font_size==FULL_BUTTON)
    {
        int real_font_size = 1;
        while (MeasureText(btn->btn_text->text->text, real_font_size)<btn->btn_box->rect.width)
        {
            real_font_size++;
        }
        btn->btn_text->text->font_size=real_font_size-1;
    }
    btn->ctx =ctx;
    btn->btn_info->dinamic_txt = NULL;
    btn->btn_info->btn_click->dinamic_txt = false;
    return btn;
}

void gui_update_button(void *btn_,void*main_) 
{
        MAIN* main = (MAIN*)main_;


    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    GUIButton* btn = (GUIButton*)btn_;
    Vector2 mouse_pos = GetMousePosition();
    btn->btn_info->btn_click->hovered = CheckCollisionPointRec(mouse_pos, btn->btn_box->rect);
    btn->btn_info->btn_click->clicked = btn->btn_info->btn_click->hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    //printf("%d",btn->btn_info->btn_click->clicked);
    
    if(btn->btn_info->btn_click->clicked)
    {
        btn->btn_info->btn_click->clicked = false;
        gui_anim->fn=btn->fn;
        gui_anim->ctx=btn->ctx;
        
    }
    if(btn->btn_info->btn_click->dinamic_txt)
    {
        btn->fn(btn->ctx);
    }
}
void gui_draw_button(void *btn_) 
{
    GUIButton* btn = (GUIButton*)btn_;
    Color cur_color = btn->btn_box->color;
    if(btn->btn_info->btn_click->hovered)
    {
        cur_color=btn->btn_info->btn_color->hovered_color;
    }
    else if (btn->btn_info->btn_click->clicked)
    {
        cur_color=btn->btn_info->btn_color->clicked_color;
    }
    
    gui_draw_box_another_color(btn->btn_box,cur_color);
    DrawRectangleLinesEx(btn->btn_box->rect, 2.0f, BLACK);
    gui_draw_text(btn->btn_text->text);
}
void gui_deleter_button(void *btn_)
{
    GUIButton* btn = (GUIButton*)btn_;
    destroy_allocator(btn->alloc);
}