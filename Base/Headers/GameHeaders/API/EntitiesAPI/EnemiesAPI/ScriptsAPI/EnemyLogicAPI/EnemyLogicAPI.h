#ifndef ENEMY_LOGIC_API_H
#define ENEMY_LOGIC_API_H


#include "GameMainTypes.h"



void enemies_finding(GAME_DATA *game_data, GAME_ANIM *game_anim);

char enemy_activation(char **col_map, int current_pos_x, int current_pos_y, int relative_pos_x, int relative_pos_y);

#endif
