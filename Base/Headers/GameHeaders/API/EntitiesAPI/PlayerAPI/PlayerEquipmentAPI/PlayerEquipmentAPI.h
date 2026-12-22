#ifndef PLAYERE_EQUIPMENT_API_H
#define PLAYERE_EQUIPMENT_API_H

#include "GameMainTypes.h"
#include "PlayerTypes.h"

void init_equipment_animations(MAIN* main);

void apply_equipment(MAIN* main, Player *player, int item_type, int index);

void update_equipment_pos(MAIN* main);

#endif

