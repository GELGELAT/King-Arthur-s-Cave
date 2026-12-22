#ifndef RENDERER_ENTITIES_API_H
#define RENDERER_ENTITIES_API_H

#include "GameMainTypes.h"
#include "raylib.h"

void draw_enemy_fn(void *enemy_, void *main_, void *ctx_);

void draw_enemy(MAIN* main);



void draw_item(MAIN* main, char **objects, int x, int y, Vector2 pos_1, Vector2 pos_2);

void player_draw(MAIN* main);

void any_coins_draw(MAIN* main, Vector2 pos, int coins_type, int frame_index, int pos_index);



#endif

