#include "AnimationStructursInitAPI.h"
#include "GameMainStruct.h"
#include "AllocatorAPI.h"
#include "LlistAPI.h"
#include "AnimationStruct.h"

AnimationMainMap* create_animation_main_map(MAIN* main)
{

    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    AnimationMainMap* animation_main_map = alloc_alloc(game_anim->alloc,sizeof(AnimationMainMap));
    animation_main_map->anim_main_map = llist_manager_create();
    return animation_main_map;

}