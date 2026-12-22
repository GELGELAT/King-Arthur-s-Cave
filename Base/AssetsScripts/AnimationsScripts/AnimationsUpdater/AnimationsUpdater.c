#include "AnimationsUpdaterAPI.h"
#include "LlistType.h"
#include "GameMainStruct.h"
#include "AnimationStruct.h"
#include "VoidAnimWorkAPI.h"
#include <stddef.h>
#include "AssetsLogicEnumsTypes.h"
#include "LlistAPI.h"

void update_all_animations(MAIN* main)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* anim_map = game_anim->maps->animation_main_map->anim_main_map;
    llist_activate(anim_map,vanim_manager_updater,NULL,NULL);
}

void update_animation(Animation* anim)
{
    if (!anim||!anim->isPlaying)
    {
        return;
    }
    int direction = anim->direction;
    if (anim->frameCount == 1)
    {
        return;
    }
    //pr_int(anim->texture.id);
    anim->framesCounter+=1;
    if (anim->framesCounter >= (anim->framesSpeed)) 
    {
        anim->framesCounter = 0;
        anim->currentFrame++;
        
        if (anim->currentFrame >= anim->frameCount) 
        {
            anim->currentFrame = 0;
        }
        if (direction == AnimWidth)
        {
            anim->cur_frameRec.x = anim->start_frameRec.x+ (anim->currentFrame * anim->frameWidth);
        }
        else
        {
            anim->cur_frameRec.y = anim->start_frameRec.y+ (anim->currentFrame * anim->frameHeight);
        }
    
    }
}
