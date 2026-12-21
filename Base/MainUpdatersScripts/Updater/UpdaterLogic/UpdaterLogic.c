#include "UpdaterLogicAPI.h"
#include "UpdaterStepAPI.h"
#include "UpdaterCameraAPI.h"
#include "ActionsUpdaterLogicAPI.h"
#include "PlayerHeadAPI.h"
#include "PlayerEquipmentAPI.h"
#include "AnimationsUpdaterAPI.h"

void GAME_UPDATE(GAME_DATA *game_data,GAME_ANIM* game_anim)
{
    game_update(game_data,game_anim);
}

void game_update(GAME_DATA *game_data,GAME_ANIM* game_anim)
{
    pos_player_updater(game_data,game_anim);
    camera_updater(game_data);
    main_action_map_updater(game_data,game_anim);
    effects_action_map_updater(game_data,game_anim);
    update_animations(game_anim);
    update_current_head(game_data);
    update_equipment_pos(game_data);
}

void update_animations(GAME_ANIM* game_anim)
{
    update_all_animations(game_anim);
}