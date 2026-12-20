#ifndef ACTIONS_MISC_API_H
#define ACTIONS_MISC_API_H


#include "PlayerTypes.h"
#include "EnemyTypes.h"

void player_animation_direction(int directing_x, int directing_y, Player *player);

void enemy_animation_direction(int directing_x, int directing_y, Enemy *enemy);

void action_deleter(void *action);

bool action_fill_check(void *data_);

void action_activation(void *action_, void *game_data_, void *game_anim_);

#endif

