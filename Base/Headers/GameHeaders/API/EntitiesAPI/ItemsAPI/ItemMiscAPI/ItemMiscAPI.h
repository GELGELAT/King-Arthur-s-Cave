#ifndef ITEM_MISC_API_H
#define ITEM_MISC_API_H
#include "GameMainTypes.h"


void item_throw(MAIN* main, char *item_type, int start_x, int start_y);

int determine_value(char *item_type);

int *get_item_type_textur_type(char *item_type);

void equipments_rand_spawn(MAIN* main);
void food_rand_spawn(MAIN* main);


#endif

