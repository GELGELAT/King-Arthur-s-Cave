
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