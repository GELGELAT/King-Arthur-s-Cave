#ifndef ZOMBIE_LOGIC_API_H
#define ZOMBIE_LOGIC_API_H
#include "GameMainTypes.h"
#include "raylib.h"
#include "EnemyTypes.h"



bool zombie_revival_move(GAME_DATA *game_data, Enemy *enemy, Vector2 *path);

bool revival_check(GAME_DATA *game_data, GAME_ANIM *game_anim, Enemy *enemy);

#endif

