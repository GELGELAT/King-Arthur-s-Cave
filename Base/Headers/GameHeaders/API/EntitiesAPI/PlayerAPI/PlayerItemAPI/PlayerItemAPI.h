#ifndef PLAYER_ITEM_API_H
#define PLAYER_ITEM_API_H

#include "GameMainTypes.h"
#include "ItemTypes.h"




Item* player_ground_check(MAIN* main, int new_x, int new_y);

Item *take_item(MAIN* main, int index);


#endif
