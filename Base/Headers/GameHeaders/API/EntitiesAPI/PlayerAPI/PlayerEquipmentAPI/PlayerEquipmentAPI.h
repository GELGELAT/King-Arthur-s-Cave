#ifndef PLAYERE_EQUIPMENT_API_H
#define PLAYERE_EQUIPMENT_API_H

#include "GameMainTypes.h"
#include "PlayerTypes.h"

void init_equipment_animations(GAME_DATA *game_data, GAME_ANIM *game_anim);

void apply_equipment(GAME_DATA *game_data, GAME_ANIM *game_anim, Player *player, int item_type, int index);

void update_equipment_pos(GAME_DATA *game_data);

#endif

