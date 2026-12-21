#ifndef GUI_TEXT_STRUCT_H
#define GUI_TEXT_STRUCT_H
#include "raylib.h"
#include "AllocatorType.h"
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
#endif
