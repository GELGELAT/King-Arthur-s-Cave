#ifndef GUI_STRUCT_H
#define GUI_STRUCT_H
#include "raylib.h"
#include "void_linked_list.h"
#include "Allocator.h"

//typedef struct GUIBox GUIBox;


typedef struct ButtonColorInfo
{
    Color hovered_color;
    Color clicked_color;
} ButtonColorInfo;
typedef struct ButtonClickInfo
{
    bool hovered;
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
    int font_size;
    char *text;
    TextPos* pos;
    Color color;
    Allocator* alloc;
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
    Rectangle rect;
    Color color;
    Allocator* alloc;
} GUIBox;

typedef struct GUIButton
{
    ButtonInfo* btn_info;
    ButtonText* btn_text;
    GUIBox* btn_box;
    void (*fn)(void* ctx);
    void* ctx;
    Allocator* alloc;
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
    MENU_AMOUNT=5,
    MENU_GEN=-1,
    MENU_START=0,
    MENU_GAME=1,
    MENU_DIED=2,
    MENU_PAUSE=3,
    MENU_EXIT=4
}GUI_MENU_TYPE;
typedef enum RENDERING_LEVEL_IN_GUI
{
    RENDERING_LEVEL_AMOUNT=4,
    RENDERING_LEVEL_ZERO,
    RENDERING_LEVEL_FIRST,
    RENDERING_LEVEL_SECOND,
    RENDERING_LEVEL_THIRD
}RENDERING_LEVEL_IN_GUI;
typedef struct gui_main_obj
{
    GUI_MENU_TYPE menu_type;
    RENDERING_LEVEL_IN_GUI render_level;
    GUI_OBJ_TYPE obj_type;
    void* object;
    Allocator* alloc;
}gui_main_obj;
typedef struct RenderingLevels
{
    LlistManager** current_canvas_map;
}RenderingLevels;
typedef struct GUI_ANIM
{
    RenderingLevels* rendering_levels;
    Allocator* alloc;
    GUI_MENU_TYPE current_menu;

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
typedef struct DivFactor
{
    int col;
    int raw;
}DivFactor;
typedef struct ScreenInfo
{
    DivFactor* div_factor;
    ScreenSize* screen_size;
    CellsSize* cell_size;
}ScreenInfo;
typedef struct ObjMaps
{
    LlistManager* objects_map;
}ObjMaps;
typedef struct MenusInfo
{
    bool* is_menu_init;
}MenusInfo;
typedef struct GUI_DATA
{
    ScreenInfo* screen_info;
    MenusInfo* menus_info;
    ObjMaps* obj_maps;
    GUI_MENU_TYPE current_menu;

    Allocator* alloc;
}GUI_DATA;

typedef struct GUI_MAIN
{
    GUI_ANIM* gui_anim;
    GUI_DATA* gui_data;
    Allocator* alloc;
}GUI_MAIN;


#endif