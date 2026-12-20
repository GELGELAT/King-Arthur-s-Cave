#ifndef GUI_RENDER_API_H
#define GUI_RENDER_API_H
#include "GUIMainType.h"


void GUI_DRAW(GUI_MAIN *gui_main);

void gui_render_canvas(GUI_DATA *gui_data, GUI_ANIM *gui_anim);

void gui_render_canvas_activate(void *obj_, void *ctx1, void *ctx2);

#endif

