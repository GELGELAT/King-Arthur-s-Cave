#ifndef GAME_MAIN_STRUCT_H
#define GAME_MAIN_STRUCT_H

#include "GameTypes.h"
#include "AnotherAnimationTypes.h"
#include "GameMainTypes.h"
#include <stdbool.h>
#include "GUIEnumType.h"
#include "AllocatorType.h"
#include "LlistType.h"
#include "StructursTypes.h"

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
typedef struct GAME_DATA
{
    Player *player;
    Maps *maps;
    Allocators *allocators;
    Misc *misc;
    Allocator* alloc;
    Structurs* struc;
} GAME_DATA;

typedef struct GAME_ANIM
{
    Animations *animations;
    Texturs *texturs;
    Allocator *anim_alloc;
    AnimationMaps *maps;
    Allocator *alloc_struct;
    Allocator* alloc;
} GAME_ANIM;
typedef struct GAME_MAIN
{
    GAME_DATA* game_data;
    GAME_ANIM* game_anim;
    Allocator *alloc;
} GAME_MAIN;

typedef struct MAIN
{
    GUI_MAIN* gui_main;
    GAME_MAIN* game_main;
    SYSTEM_MODE sys_mode;
    bool is_game_init;
    bool is_game_create;
}MAIN;
#endif