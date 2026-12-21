#ifndef ENEMIES_STRUCTURS_INIT_API
#define ENEMIES_STRUCTURS_INIT_API

#include "GameMapsTypes.h"
#include "AllocatorType.h"
#include "GameMiscTypes.h"

EnemyMap* create_enemy_map(int enemy_indexes,int tilesX,int tilesY);

Path* create_path_structur(int tilesX,int tilesY);
#endif
