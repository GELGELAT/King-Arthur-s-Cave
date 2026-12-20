#ifndef GUIButton_H
#define GUIButton_H
#include "GUIVObjectsLogic.h"


GUIButton *gui_obj_create_button(GUI_DATA *gui_data, Vector2 start_rel_pos, Vector2 end_rel_pos, char *text, void (*fn)(void *ctx), void *ctx, Color color, int font_size);

void gui_update_button(void *btn_);

void gui_draw_button(void *btn_);

void gui_deleter_button(void *btn_);

#endif

