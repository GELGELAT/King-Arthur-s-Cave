#ifndef ACTIONS_TILES_LOGIC_API_H
#define ACTIONS_TILES_LOGIC_API_H

#include "raylib.h"
#include "GameMainTypes.h"
void actions_mark_tiles(GAME_DATA *game_data, Vector2 current_pos, Vector2 *mark_increments, int amount_increments);

void actions_clear_mark_tiles(GAME_DATA *game_data);

bool actions_mouse_click_check(GAME_DATA *game_data, Vector2 mouse_click);

void init_actions_tiles_queue(GAME_DATA *game_data, GAME_ANIM *game_anim);

#endif

