#ifndef ENEMYSPAWN_H
#define ENEMYSPAWN_H

#include "EnemyLogic.h"
#include <stdint.h>
typedef enum ENEMY_QUEUE
{
    ENEMY_MAP  = 1,
    ENEMY_QUEUE  = 2
} ENEMY_QUEUE;
void spawn_enemy(GAME_ANIM *game_anim, GAME_DATA *game_data, int pos_x, int pos_y, int enemy_index, int enemy_type, int skin);


Enemy *create_enemy(GAME_ANIM *game_anim, int enemy_indexes, int enemy_type, int start_posX, int start_posY, int skin);

void append_enemy_to_queue(GAME_DATA *game_data, GAME_ANIM *game_anim, Enemy *enemy, int map_index);

void enemy_map_put_away_from_move_queue(void *enemy);

bool enemy_map_match_id(void *enemy_, void *index_);

void delete_from_enemy_map(GAME_DATA *game_data, int id, ENEMY_QUEUE pool_id);


#endif


