#include "AnimationStructursInitAPI.h"
#include "GameMainStruct.h"
#include "AllocatorAPI.h"
#include "LlistAPI.h"
#include "AnimationStruct.h"

AnimationMainMap* create_animation_main_map(GAME_ANIM* game_anim)
{

    AnimationMainMap* animation_main_map = alloc_alloc(game_anim->alloc_struct,sizeof(AnimationMainMap));
    animation_main_map->anim_main_map = llist_manager_create();
    return animation_main_map;

}