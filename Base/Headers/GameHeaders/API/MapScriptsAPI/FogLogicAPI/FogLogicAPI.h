#ifndef FOG_LOGIC_API_H
#define FOG_LOGIC_API_H
#include "GameMainTypes.h"

void map_in_fog(GAME_DATA *game_data);

void player_review(GAME_DATA *game_data);

char colid_fog_check(char **col_map, int current_pos_x, int current_pos_y, int relative_pos_x, int relative_pos_y);


#endif

