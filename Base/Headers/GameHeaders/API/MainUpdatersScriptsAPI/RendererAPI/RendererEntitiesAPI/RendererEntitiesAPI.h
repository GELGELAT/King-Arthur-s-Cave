#ifndef RENDERER_ENTITIES_API_H
#define RENDERER_ENTITIES_API_H

#include "GameMainTypes.h"
#include "raylib.h"

void draw_enemy_fn(void *enemy_, void *game_data_, void *game_anim_);

void draw_enemy(GAME_DATA *game_data, GAME_ANIM *game_anim);



void draw_item(GAME_DATA *game_data, GAME_ANIM *game_anim, char **objects, int x, int y, Vector2 pos_1, Vector2 pos_2);

void player_draw(GAME_DATA *game_data);

void any_coins_draw(GAME_ANIM *game_anim, Vector2 pos, int coins_type, int frame_index, int pos_index);



#endif

