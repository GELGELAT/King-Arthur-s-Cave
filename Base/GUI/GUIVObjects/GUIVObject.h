#ifndef GUI_VOBJECT_H
#define GUI_VOBJECT_H

typedef enum GUI_OBJ_TYPE
{
    TEXT,
    BUTTON,
    RECTANGALE,
    GUI_ANIMATION
}GUI_OBJ_TYPE;
typedef enum GUI_MENU_TYPE
{
    START,
    GAME,
    DIED,
    PAUSE
}GUI_MENU_TYPE;

typedef struct GUI_main_obj
{
    GUI_MENU_TYPE menu_type;
    GUI_OBJ_TYPE obj_type;
    void* object;
}GUI_main_obj;


#endif

