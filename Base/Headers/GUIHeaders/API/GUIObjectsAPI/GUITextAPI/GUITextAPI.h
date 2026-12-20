#ifndef GUI_TEXT_API_H
#define GUI_TEXT_API_H
#include "raylib.h"
#include "GUITextType.h"
#include "GUIMainType.h"


GUIText *gui_obj_create_text(GUI_DATA *gui_data, char *txt, Vector2 start_rel_pos, Vector2 end_rel_pos, int font_size, Color color);
void gui_draw_text(void *text_);

char *gui_misc_get_txt(char *txt_);

void gui_deleter_text(void *txt_);

#endif

