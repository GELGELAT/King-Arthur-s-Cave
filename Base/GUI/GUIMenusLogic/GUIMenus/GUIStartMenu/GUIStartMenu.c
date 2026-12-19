#include "GUIStartMenu.h"

void gui_menu_create_start(GUI_DATA* gui_data,GUI_ANIM*gui_anim)
{
    // тест
    GUIBox* rec= gui_obj_create_box(gui_data,(Vector2){14,8},(Vector2){26,10},RED);
    GUIBox* rec1= gui_obj_create_box(gui_data,(Vector2){26,8},(Vector2){12,19},GREEN);
    gui_vobj_append(gui_data,rec,BOX,START,FIRST);
    gui_vobj_append(gui_data,rec1,BOX,START,FIRST);

}
