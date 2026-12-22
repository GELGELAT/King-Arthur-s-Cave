#include "AnimationsLogicAPI.h"
#include <math.h>
#include <stddef.h>
#include "EnemyStruct.h"
#include "ItemStruct.h"
#include "ActionStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include "GameMainStruct.h"
#include "PlayerStruct.h"
#include "VoidAnimWorkAPI.h"
#include "EnemyMiscAPI.h"

void draw_animation(Animation* anim,Vector2 pos,int size_x,int size_y,int pos_index,float rotate, Color color) 
{
    if (anim == NULL)
    {
        return;
    }
    int rand_pos[5][2] = {{0,0},{0,32},{32,0},{32,32},{0,0}};
    if (!anim->isPlaying)
    {
        return;
    }
    Rectangle dest = {pos.x+rand_pos[pos_index][0],pos.y+rand_pos[pos_index][1],size_x,size_y};
    DrawTexturePro(anim->texture,anim->cur_frameRec,dest,(Vector2){0,0}, rotate, color);
}
void append_player_anim_to_arr(MAIN* main,Animation** anim)
{

    vanim_append_anim_2_ptr_to_llist(main,anim);

}

void append_item_anim_to_arr(MAIN* main,Animation* anim)
{
    vanim_append_anim_ptr_to_llist(main,anim);
    
}

void delete_from_item_anim_queue(MAIN* main,Item* item)
{
    vanim_delete_anim_ptr_from_llist(main,item->cur_anim);
}



void append_to_anim_enemy_list_updater(MAIN* main,Enemy* enemy)
{//связали монстра с анимацией и апдейтором
    if (enemy->current_animation != NULL)
    { 
        vanim_append_anim_2_ptr_to_llist(main,enemy->current_animation);
    }
    if (enemy->enemy_current_effects->current_attack_animation[0] == NULL)
    {
        vanim_append_anim_2_ptr_to_llist(main,enemy->enemy_current_effects->current_attack_animation);
    }
        
}
void delete_from_anim_enemy_list_updater(MAIN* main,Enemy* enemy)
{
    vanim_delete_anim_2_ptr_from_llist(main,enemy->enemy_current_effects->current_attack_animation);
    vanim_delete_anim_2_ptr_from_llist(main,enemy->current_animation);
}
void play_full_animation(MAIN* main,Action* action,float directing_x,float directing_y)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    if (action->misc->max_fill == 2)
    {
        Animation* current_animation;
        if (action->object->object_type == ENEMY_ASSET)
        {
            Enemy* enemy = get_enemy_from_enemy_map(main,action->object->object_index);
            current_animation = enemy->current_animation[0];
        }
        else if (action->object->object_type == PLAYER_ASSET)
        {
            
            current_animation = game_data->player->current_animations->current_anim[0];
        }
        directing_x *=64;
        directing_y *=64;
        if (directing_x<0)
        {
            directing_x *=-1;
        }
        if (directing_y<0)
        {
            directing_y *=-1;
        }
        float full_path = sqrtf(directing_x*directing_x+directing_y*directing_y);
        
        if (full_path == 0)
        {
            float speed = action->misc->speed;
            float amount_frames = current_animation->frameCount* action->misc->amount_full_moves*speed;
            action->misc->max_fill = amount_frames-1;
            current_animation->framesSpeed = speed;
            return;
        }
        float speed = action->misc->speed;
        float full_play_time = full_path /speed;
        float amount_frames = current_animation->frameCount* action->misc->amount_full_moves;
        float per_one_frame_speed = full_play_time/amount_frames;
        current_animation->framesSpeed = per_one_frame_speed;
        
    }
}