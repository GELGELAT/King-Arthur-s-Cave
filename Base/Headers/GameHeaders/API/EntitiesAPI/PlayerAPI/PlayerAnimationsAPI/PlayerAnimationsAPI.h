#ifndef PLAYER_ANIMATIONS_API_H
#define PLAYER_ANIMATIONS_API_H

#include "AnimationTypes.h"
#include "GameMainTypes.h"



void player_anim_init(MAIN* main);

void init_player_animations(MAIN* main);

int get_current_animation(Animation *current_animation);

#endif


