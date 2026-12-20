#ifndef PLAYERITEM_H
#define PLAYERITEM_H

#include "PlayerLogic.h"




Item* player_ground_check(GAME_DATA *game_data, GAME_ANIM *game_anim, int new_x, int new_y);

Item *take_item(GAME_DATA *game_data, GAME_ANIM *game_anim, int index);


#endif
