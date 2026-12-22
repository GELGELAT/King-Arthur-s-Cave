#include "GUITextAPI.h"
#include "AllocatorStruct.h"
#include <stdlib.h>

#include "AllocatorAPI.h"
#include "GUITextStruct.h"
#include "GUITextStruct.h"
#include "GUITextAPI.h"
#include "GUICellsAPI.h"
 #include "GameMainTypes.h"

GUIText* gui_obj_create_text(MAIN* main,char* txt,
    Vector2 start_rel_pos, Vector2 end_rel_pos,
    int font_size,
    Color color )
{
    Allocator* alloc = create_alloc(sizeof(GUIText)+sizeof(TextPos));
    GUIText* text = alloc_alloc(alloc,sizeof(GUIText));
    text->alloc=alloc;
    text->color=color;
    text->text = txt;
    text->pos=alloc_alloc(alloc,sizeof(TextPos ));
    text->pos->start=gui_from_rel_pos_to_screen_pos(main,start_rel_pos);
    text->pos->end=gui_from_rel_pos_to_screen_pos(main,end_rel_pos);
    text->font_size=font_size;
    return text;
}
void gui_draw_text(void *text_) 
{
    GUIText*text =(GUIText*)text_;
    float start_x=text->pos->start.x;
    float start_y=text->pos->start.y;
    float end_x=text->pos->end.x;
    float end_y=text->pos->end.y;

    int size = MeasureText(text->text, text->font_size);
    int center_x = (int)(start_x + (end_x- start_x - size) / 2);
    int center_y = (int)(start_y + (end_y- start_y- text->font_size) / 2);
    DrawText(text->text, center_x, center_y, text->font_size, text->color);
}
char* gui_misc_get_txt(char* txt_)
{
    size_t len =0;
    while (txt_[len]!='\0')
    {
        len++;
    }
    
    char* txt = malloc(sizeof(char)*len+1);
    for (size_t i = 0; i < len; i++)
    {
        txt[i]=txt_[i];
    }
    txt[len]='\0';
    return txt;
}
void gui_deleter_text(void *txt_)
{
    GUIText* txt = (GUIText*)txt_;
    destroy_allocator(txt->alloc);
}

char* gui_int_to_str(int value) 
{
    char *buf = malloc(32);
    if (!buf) return NULL;
    snprintf(buf, 32, "%d", value);
    return buf;
}