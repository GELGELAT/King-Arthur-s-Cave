#include "GUIStartMenu.h"
void btn_sex(void* n)
{
    printf("sex");
}
void gui_menu_create_start(GUI_DATA* gui_data,GUI_ANIM*gui_anim)
{
    char* sex=malloc(sizeof(char)*4);
    sex[0]='s';
    sex[1]='e';
    sex[2]='x';
    sex[3]='\0';
    GUIButton* btn = gui_obj_create_button(gui_data,
    (Vector2){14,8},(Vector2){26,10},
    sex,btn_sex,NULL,RED,50);
    gui_vobj_append(gui_data,btn,BUTTON,START,FIRST);
}

void gui_btn_start()
{
    
}