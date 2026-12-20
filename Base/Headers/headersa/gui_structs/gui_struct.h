#ifndef GUI_STRUCT_H
#define GUI_STRUCT_H
#include "raylib.h"
#include "void_linked_list.h"
#include "Allocator.h"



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


typedef struct GUIButton
{
    ButtonInfo* btn_info;
    ButtonText* btn_text;
    GUIBox* btn_box;
    void (*fn)(void* ctx);
    void* ctx;
    Allocator* alloc;
} GUIButton;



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