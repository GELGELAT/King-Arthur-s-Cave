#ifndef GUI_STRUCT_H
#define GUI_STRUCT_H
#include "raylib.h"
#include "void_linked_list.h"
#include "Allocator.h"

//typedef struct GUIBox GUIBox;
typedef struct ScreenSize
{
    int screen_width;
    int screen_height;
}ScreenSize;
typedef struct CellsSize
{
    float cell_width;
    float cell_height;
}CellsSize;
typedef struct ScreenInfo
{
    ScreenSize* screen_size;
    CellsSize* cell_size;
}ScreenInfo;
typedef struct ObjMaps
{
    LlistManager* objects_map;
}ObjMaps;
typedef struct GUI_DATA
{
    ScreenInfo* screen_info;
    ObjMaps* obj_maps;
    Allocator* alloc;
}GUI_DATA;
typedef struct ButtonColorInfo
{
    Color hovered_color;
    Color pressed_color;
    Color clicked_color;
} ButtonColorInfo;
typedef struct ButtonClickInfo
{
    bool hovered;
    bool pressed;
    bool clicked;
} ButtonClickInfo;
typedef struct ButtonInfo
{
    ButtonClickInfo* btn_click;
    ButtonColorInfo* btn_color;
} ButtonInfo;
typedef struct TextPos
{
    Vector2 start;
    Vector2 end;

} TextPos;

typedef struct GUIText
{
    char *text;
    TextPos* pos;
    Color color;
} GUIText;
typedef struct ButtonText
{
    GUIText* text;
} ButtonText;
typedef struct BoxPos
{
    Vector2* start;
    Vector2* end;
} BoxPos;

typedef struct GUIBox
{
    BoxPos* pos;
    Rectangle rect;
    Color color;
} GUIBox;
typedef struct GUIButton
{
    ButtonInfo* btn_info;
    ButtonText* btn_text;
    GUIBox* btn_box;
} GUIButton;


typedef enum GUI_OBJ_TYPE
{
    TEXT,
    BUTTON,
    BOX,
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
typedef struct RenderingLevels
{
    LlistManager** current_canvas_map;
}RenderingLevels;
typedef struct GUI_ANIM
{
    RenderingLevels* rendering_levels;
    GUI_MENU_TYPE current_menu;
    Allocator* alloc;

}GUI_ANIM;
typedef struct ScreenSize
{
    int screen_width;
    int screen_height;
}ScreenSize;
typedef struct CellsSize
{
    float cell_width;
    float cell_height;
}CellsSize;
typedef struct ScreenInfo
{
    ScreenSize* screen_size;
    CellsSize* cell_size;
}ScreenInfo;
typedef struct ObjMaps
{
    LlistManager* objects_map;
}ObjMaps;
typedef struct GUI_DATA
{
    ScreenInfo* screen_info;
    ObjMaps* obj_maps;
    Allocator* alloc;
}GUI_DATA;

typedef struct GUI_MAIN
{
    GUI_ANIM* gui_anim;
    GUI_DATA* gui_data;
    Allocator* alloc;
}GUI_MAIN;


#endif