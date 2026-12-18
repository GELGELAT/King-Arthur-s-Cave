#include "GUICells.h"


Vector2 gui_from_cell_to_pos(GUI_DATA gui_data,int col, int raw)
{
    return (Vector2){col*gui_data.screen_info->cell_size->cell_width
        ,raw*gui_data.screen_info->cell_size->cell_height};
}
