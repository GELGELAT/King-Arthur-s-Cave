#include "GUICellsAPI.h"

#include "GUIMainStruct.h"

Vector2 gui_from_rel_pos_to_screen_pos(GUI_DATA* gui_data,Vector2 rel_pos)
{
    return (Vector2){rel_pos.x *gui_data->screen_info->cell_size->cell_width
        ,rel_pos.y *gui_data->screen_info->cell_size->cell_height};
}
