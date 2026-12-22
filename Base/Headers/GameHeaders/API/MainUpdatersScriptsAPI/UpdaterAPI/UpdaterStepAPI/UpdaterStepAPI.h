#ifndef UPDATER_STEP_API_H
#define UPDATER_STEP_API_H
#include "GameMainTypes.h"

void pos_player_updater(MAIN* main);

void after_step(MAIN* main);

void enemies_actions_logic(MAIN* main);

void player_actions_logic(MAIN* main);
void card_actions_logic(MAIN* main);
void moves_actions_logic(MAIN* main, int *player_step_direction);
#endif
