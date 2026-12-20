#ifndef GUIBox_H
#define GUIBox_H
#include "GUIVObjectsLogic.h"

GUIBox *gui_obj_create_box(GUI_DATA *gui_data, Vector2 start_rel_pos, Vector2 end_rel_pos, Color color);

void gui_draw_box_another_color(GUIBox *box, Color color);

void gui_draw_box(void *box_);

void gui_deleter_box(void *box_);

#endif

