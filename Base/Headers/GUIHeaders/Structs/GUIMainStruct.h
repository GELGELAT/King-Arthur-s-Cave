#ifndef GUI_MAIN_STRUCT_H
#define GUI_MAIN_STRUCT_H
#include "AllocatorType.h"
#include "GUIEnumType.h"
#include "LlistType.h"
#include <stdbool.h>

typedef struct RenderingLevels
{
    LlistManager** current_canvas_map;
}RenderingLevels;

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

typedef struct GUI_ANIM
{
    RenderingLevels* rendering_levels;
    Allocator* alloc;
    GUI_MENU_TYPE current_menu;
    void (*fn)(void* ctx);
    void* ctx;
}GUI_ANIM;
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