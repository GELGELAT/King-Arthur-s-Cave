

#ifndef ENEMY_MOVE_API_H
#define ENEMY_MOVE_API_H

#include "GameMainTypes.h"
#include "EnemyTypes.h"


void enemies_moving(GAME_DATA *game_data, GAME_ANIM *game_anim);

void enemy_moving(void *enemy_, void *game_data_, void *game_anim_);




void enemy_attack(GAME_DATA *game_data, Enemy *enemy);

void enemy_fast_attack(GAME_DATA *game_data, GAME_ANIM *game_anim, Enemy *enemy_attacker, Enemy *enemy_accepting);


#endif

