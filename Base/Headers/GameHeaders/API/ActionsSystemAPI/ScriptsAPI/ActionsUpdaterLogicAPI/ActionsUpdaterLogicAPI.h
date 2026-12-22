#ifndef ACTIONS_UPDATER_LOGIC_API_H
#define ACTIONS_UPDATER_LOGIC_API_H

#include "GameMainTypes.h"
#include "ActionTypes.h"




void main_action_map_updater(MAIN* main);

void main_action_map_updater_check(void *action_, void *main_, void *ctx_);

void effects_action_map_updater(MAIN* main);

void append_action_to_actions_map(MAIN* main, Action *action);

#endif