#ifndef GUI_BUTTON_STRUCT_H
#define GUI_BUTTON_STRUCT_H
#include "raylib.h"
#include "AllocatorType.h"
#include "GUITextType.h"
#include "GUIBoxType.h"
typedef struct ButtonColorInfo
{
    Color hovered_color;
    Color clicked_color;
} ButtonColorInfo;
typedef struct ButtonClickInfo
{
    bool dinamic_txt;
    bool hovered;
    bool clicked;
} ButtonClickInfo;
typedef struct ButtonInfo
{
    ButtonClickInfo* btn_click;
    ButtonColorInfo* btn_color;
    void* dinamic_txt;
} ButtonInfo;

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
#endif
