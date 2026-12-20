#ifndef PLAYER_ANIMATIONS_API_H
#define PLAYER_ANIMATIONS_API_H

#include "AnimationTypes.h"
#include "GameMainTypes.h"



void player_anim_init(GAME_DATA *game_data, GAME_ANIM *game_anim);

void init_player_animations(GAME_DATA *game_data);

int get_current_animation(Animation *current_animation);

#endif


