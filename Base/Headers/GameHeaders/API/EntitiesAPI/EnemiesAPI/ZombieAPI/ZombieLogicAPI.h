#ifndef ZOMBIE_LOGIC_API_H
#define ZOMBIE_LOGIC_API_H
#include "GameMainTypes.h"
#include "raylib.h"
#include "EnemyTypes.h"



bool zombie_revival_move(MAIN* main, Enemy *enemy, Vector2 *path);

bool revival_check(MAIN* main, Enemy *enemy);

#endif

