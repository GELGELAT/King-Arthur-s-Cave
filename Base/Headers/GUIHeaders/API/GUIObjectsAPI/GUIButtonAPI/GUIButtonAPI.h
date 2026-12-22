#ifndef GUI_BUTTON_API_H
#define GUI_BUTTON_API_H

#include "GUIMainType.h"
#include "GameMainTypes.h"

#include "raylib.h"
#include "GUIButtonType.h"


GUIButton *gui_obj_create_button(MAIN* main, Vector2 start_rel_pos, Vector2 end_rel_pos, char *text, void (*fn)(void *ctx), void *ctx, Color color, int font_size);


void gui_update_button(void *btn_, void*main_);

void gui_draw_button(void *btn_);

void gui_deleter_button(void *btn_);

#endif

