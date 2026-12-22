#ifndef ENEMY_MISC_API_H
#define ENEMY_MISC_API_H

#include "EnemyTypes.h"
#include "GameMainTypes.h"

void plus_to_stamina(Enemy *enemy);

void enemy_life_check(MAIN* main, Enemy *enemy);

void items_drop(MAIN* main, Enemy *enemy, int enemy_x, int enemy_y);

void enemies_rand_spawn(MAIN* main);

Enemy *get_enemy_from_enemy_map(MAIN* main, int enemy_index);

#endif


