#ifndef ACTIONS_UPDATER_LOGIC_API_H
#define ACTIONS_UPDATER_LOGIC_API_H

#include "GameMainTypes.h"
#include "ActionTypes.h"




void main_action_map_updater(GAME_DATA *game_data, GAME_ANIM *game_anim);

void main_action_map_updater_check(void *action_, void *game_data_, void *game_anim_);

void effects_action_map_updater(GAME_DATA *game_data, GAME_ANIM *game_anim);

void append_action_to_actions_map(GAME_DATA *game_data, Action *action);

#endif