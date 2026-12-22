#ifndef GUI_BOX_API_H
#define GUI_BOX_API_H
#include "GUIMainType.h"
#include "GameMainTypes.h"

#include "raylib.h"
#include "GUIBoxType.h"


GUIBox *gui_obj_create_box(MAIN* main, Vector2 start_rel_pos, Vector2 end_rel_pos, Color color);

void gui_draw_box_another_color(GUIBox *box, Color color);

void gui_draw_box(void *box_);

void gui_deleter_box(void *box_);

#endif

