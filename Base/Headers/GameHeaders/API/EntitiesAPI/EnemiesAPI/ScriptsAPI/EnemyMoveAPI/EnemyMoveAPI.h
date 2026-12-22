

#ifndef ENEMY_MOVE_API_H
#define ENEMY_MOVE_API_H

#include "GameMainTypes.h"
#include "EnemyTypes.h"


void enemies_moving(MAIN* main);

void enemy_moving(void *enemy_, void *main_, void *ctx_);





void enemy_attack(MAIN* main, Enemy *enemy);

void enemy_fast_attack(MAIN* main, Enemy *enemy_attacker, Enemy *enemy_accepting);

#endif

