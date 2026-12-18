#ifndef GUI_DATA_STRUCT_H
#define GUI_DATA_STRUCT_H
#include "void_linked_list.h"
#include "GUIVObject.h"
#include "Allocator.h"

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


#endif