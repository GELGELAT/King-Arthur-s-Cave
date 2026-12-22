#include "UpdaterLogicAPI.h"
#include "UpdaterStepAPI.h"
#include "UpdaterCameraAPI.h"
#include "ActionsUpdaterLogicAPI.h"
#include "PlayerHeadAPI.h"
#include "PlayerEquipmentAPI.h"
#include "AnimationsUpdaterAPI.h"

void GAME_UPDATE(MAIN* main)
{
    game_update(main);
}

void game_update(MAIN* main)
{
    pos_player_updater(main);
    camera_updater(main);
    main_action_map_updater(main);
    effects_action_map_updater(main);
    update_animations(main);
    update_current_head(main);
    update_equipment_pos(main);
}

void update_animations(MAIN* main)
{
    update_all_animations(main);
}