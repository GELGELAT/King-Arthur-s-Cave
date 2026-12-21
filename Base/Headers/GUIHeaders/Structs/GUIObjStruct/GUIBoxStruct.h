#ifndef GUI_BOX_STRUCT_H
#define GUI_BOX_STRUCT_H
#include "AllocatorType.h"
#include "raylib.h"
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
#endif