#ifndef ITEM_SPAWN_API_H
#define ITEM_SPAWN_API_H

#include "ItemTypes.h"
#include "AnimationStruct.h"
#include "GameMainTypes.h"

Item* spawn_item(MAIN* main, int pos_x, int pos_y, char *item_type);

Item *create_item(MAIN* main,int index, int pos_x, int pos_y, char *item_type);


void append_to_items_map(MAIN* main, Item *item);

void delete_from_items_map(MAIN* main, Item *item);


bool item_match(void *item1_, void *item2_);

void item_deleter(void *item_);

Item *item_get_by_index(MAIN* main, int index);

bool item_match_by_index(void *item1_, void *index_);

Animation create_item_animation(MAIN* main, int object_type, int textur_type, int object_id);

#endif

