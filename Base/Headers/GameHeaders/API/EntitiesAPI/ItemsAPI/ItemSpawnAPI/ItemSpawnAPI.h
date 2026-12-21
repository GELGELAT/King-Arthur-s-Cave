#ifndef ITEM_SPAWN_API_H
#define ITEM_SPAWN_API_H

#include "ItemTypes.h"
#include "AnimationStruct.h"
#include "GameMainTypes.h"

Item* spawn_item(GAME_DATA *game_data, GAME_ANIM *game_anim, int pos_x, int pos_y, char *item_type);

Item *create_item(GAME_ANIM *game_anim,int index, int pos_x, int pos_y, char *item_type);


void append_to_items_map(GAME_DATA *game_data, Item *item);

void delete_from_items_map(GAME_DATA *game_data, Item *item);


bool item_match(void *item1_, void *item2_);

void item_deleter(void *item_);

Item *item_get_by_index(GAME_DATA *game_data, int index);

bool item_match_by_index(void *item1_, void *index_);

Animation create_item_animation(GAME_ANIM *game_anim, int object_type, int textur_type, int object_id);

#endif

