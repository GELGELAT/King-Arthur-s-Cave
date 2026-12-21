#ifndef ANIMATIONS_INIT_API_H
#define ANIMATIONS_INIT_API_H
#include "AnimationStruct.h"
#include "GameMainTypes.h"
#include "AllocatorType.h"
void create_animations(GAME_DATA *game_data, GAME_ANIM *game_anim);

Animation create_animation(Texture2D textur, int direction, int frame_count, int frame_width, int frame_height, Rectangle start_frame, int anim_speed, Allocator *alloc);

Animations *create_animations_struct(Allocator *alloc);


#endif


