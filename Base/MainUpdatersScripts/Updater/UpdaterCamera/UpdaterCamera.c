#include "UpdaterCameraAPI.h"
#include "GameMainStruct.h"
#include "GameMiscStruct.h"
#include "PlayerStruct.h"

void camera_updater(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    game_data->misc->camera.offset = (Vector2){ game_data->misc->monitor_size->monitor_width/2.0f, game_data->misc->monitor_size->monitor_height/2.0f };
    game_data->misc->camera.target = game_data->player->player_pos->position_pixels->pos_pixels;;
}
