#include "ActionWithoutAPI.h"
#include "ActionStruct.h"
#include "ActionsEnumsTypes.h"
#include <stddef.h>
#include "AssetsLogicEnumsTypes.h"
#include "GameMainStruct.h"
#include "EnemyStruct.h"
#include "PlayerStruct.h"
#include "ActionsUpdaterLogicAPI.h"
#include "EnemyMiscAPI.h"
#include "ActionsMiscAPI.h"
#include "AnimationsLogicAPI.h"
#include "PlayerMoveAPI.h"
#include "EnemyMoveAPI.h"
#include "MiscScriptsAPI.h"
#include "StructursInitAPI.h"
#include "ActionsVars.h"
#include "GameMapsStruct.h"
#include "AssetsAnimSpeedEnumsTypes.h"
#include "EnemyLogicEnumsTypes.h"
#include "TextursLogicAPI.h"
#include "EnemySpawnAPI.h"

void without_movement_action_update(GAME_DATA* game_data,GAME_ANIM* game_anim,Action* action)
{
    int during_type = action->main->during_type;
    if (during_type == END)
    {
        int* current_state = &action->misc->current_state;

        int object_type = action->object->object_type;
        int* action_type = action->main->action_type;

        float old_tile_x = action->pos->old_tile.x;
        float old_tile_y = action->pos->old_tile.y;
        float new_tile_x = action->pos->new_tile.x;
        float new_tile_y = action->pos->new_tile.y;
        float directing_x = new_tile_x-old_tile_x;
        float directing_y = new_tile_y-old_tile_y;
        if (*current_state== ZERO_STAGE)
        {
            Action* beginning_action = action->queue->beginning_action;
            if (beginning_action !=NULL)
            {
                append_action_to_actions_map(game_data,beginning_action);
            }
            if (object_type == ENEMY_ASSET)
            {
                int enemy_index = action->object->object_index;
                Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                if (action_type[0] == MOVING)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->walk;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == ATTACK)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->attack;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == PREPARATION)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    enemy->enemy_misc->activated = true;
                }
                else if (action_type[0] == DIE)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->corpse;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    
                }
                enemy_animation_direction(directing_x,directing_y,enemy);
                
            }
            else if (object_type == PLAYER_ASSET)
            {
                if (action_type[0] == MOVING)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_walk_animation;
                }
                else if (action_type[0] == ATTACK)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_attack_animation;
                }
                else if (action_type[0] == MINE)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_mine_animation;
                }
                player_animation_direction(directing_x,directing_y,game_data->player);
            }
            
        
            
            *current_state = FIRST_STAGE;
        }
        if (*current_state==FIRST_STAGE)
        {
            bool ending_flag_x = false;
            bool ending_flag_y = false;
            float speed = action->misc->speed;
            action->misc->current_fill+=speed;
            if (action->misc->current_fill <action->misc->max_fill)
            {
                
    
            }
            else
            {
                ending_flag_x = true;
            }
            
            
            if (ending_flag_x || ending_flag_y)
            {
                bool next_action_flag = false;
                Action* ending_action = action->queue->ending_action;
                if (ending_action !=NULL)
                {
                    if (object_type == PLAYER_ASSET)
                    {
                        if (action_type[0] == ATTACK)
                        {
                            player_attaks(game_data,game_anim,action->pos->new_tile.x,action->pos->new_tile.y);
                        }
                    }
                    else if (object_type == ENEMY_ASSET)
                    {
                        int enemy_index = action->object->object_index;
                        Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                        if (action_type[0] == ATTACK)
                        {
                            enemy_attack(game_data,enemy);
                        }
                        
                    }
                    append_action_to_actions_map(game_data,ending_action);
                    next_action_flag = true;
                }

                if (!next_action_flag)
                {
                    if (object_type == ENEMY_ASSET)
                    {
                        if (action_type[0] == DIE)
                        {
                            
                            int enemy_index = action->object->object_index;
                            Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                            int enemy_x = (int)enemy->enemy_position->position_tiles->pos_tiles.x;
                            int enemy_y = (int)enemy->enemy_position->position_tiles->pos_tiles.y;
                            items_drop(game_data,game_anim,enemy,(int)enemy_x,(int)enemy_y);
                            game_data->maps->cells_map->cells[enemy_x][enemy_y]->objects[2] = NULL;
                            game_data->maps->collision_map->grid[enemy_x][enemy_y] = 'f';
                            game_data->maps->enemy_map->index_map[enemy_x][enemy_y] = -1;
                        }
                        else
                        {
                        
                            int enemy_index = action->object->object_index;
                            Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                            enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                            enemy->current_animation[0]->currentFrame =rand_num_within(0,3);
                        }
                        
                    }
                    else if (object_type == PLAYER_ASSET)
                    {
                        game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_breathe_animation;
                    }
                }
                
                action->misc->current_fill = action->misc->max_fill;
            }
        }
        
    }
    else if (during_type == DURING)
    {

        int* current_state = &action->misc->current_state;

        int object_type = action->object->object_type;
        int* action_type = action->main->action_type;

        float old_tile_x = action->pos->old_tile.x;
        float old_tile_y = action->pos->old_tile.y;
        float new_tile_x = action->pos->new_tile.x;
        float new_tile_y = action->pos->new_tile.y;
        float directing_x = new_tile_x-old_tile_x;
        float directing_y = new_tile_y-old_tile_y;
        if (*current_state== ZERO_STAGE)
        {
            Action* beginning_action = action->queue->beginning_action;
            if (beginning_action !=NULL)
            {
                append_action_to_actions_map(game_data,beginning_action);
            }
            if (object_type == ENEMY_ASSET)
            {
                int enemy_index = action->object->object_index;
                Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                if (action_type[0] == MOVING)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->walk;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == ATTACK)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->attack;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == PREPARATION)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    enemy->enemy_misc->activated = true;
                }
                else if (action_type[0] == FALL)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->fall;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    
                }
                else if (action_type[0] == CORPSE)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->corpse;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    
                }
                enemy_animation_direction(directing_x,directing_y,enemy);
            }
            else if (object_type == PLAYER_ASSET)
            {
                if (action_type[0] == MOVING)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_walk_animation;
                }
                else if (action_type[0] == ATTACK)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_attack_animation;
                }
                else if (action_type[0] == MINE)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_mine_animation;
                }
                player_animation_direction(directing_x,directing_y,game_data->player);
            }
            play_full_animation(game_data,action,directing_x,directing_y);
        
            
            *current_state = FIRST_STAGE;
        }
        if (*current_state==FIRST_STAGE)
        {
            bool ending_flag_x = false;
            bool ending_flag_y = false;

            action->misc->current_fill+=1;
            if (action->misc->current_fill <action->misc->max_fill)
            {
                
    
            }
            else
            {
                ending_flag_x = true;
            }
            
            
            if (ending_flag_x || ending_flag_y)
            {
                bool next_action_flag = false;
                Action* ending_action = action->queue->ending_action;
                if (ending_action !=NULL)
                {
                    if (object_type == PLAYER_ASSET)
                    {
                        if (action_type[0] == ATTACK)
                        {
                            player_attaks(game_data,game_anim,action->pos->new_tile.x,action->pos->new_tile.y);
                        }
                    }
                    else if (object_type == ENEMY_ASSET)
                    {
                        int enemy_index = action->object->object_index;
                        Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                        if (action_type[0] == ATTACK)
                        {
                            enemy_attack(game_data,enemy);
                        }
                        
                    }
                    
                    append_action_to_actions_map(game_data,ending_action);
                    next_action_flag = true;
                }

                if (!next_action_flag)
                {
                    if (object_type == ENEMY_ASSET)
                    {
                        if (action_type[0] == CORPSE)
                        {

                        }
                        else
                        {
                            //pr_int(444);
                            int enemy_index = action->object->object_index;
                            Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                            enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                            enemy->current_animation[0]->currentFrame =rand_num_within(0,3);
                        }
                        
                        
                        
                    }
                    else if (object_type == PLAYER_ASSET)
                    {
                        game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_breathe_animation;
                    }
                }
                
                action->misc->current_fill = action->misc->max_fill;
            }
        }
    }
    else if (during_type == START)
    {
        int* current_state = &action->misc->current_state;

        int object_type = action->object->object_type;
        int* action_type = action->main->action_type;

        float old_tile_x = action->pos->old_tile.x;
        float old_tile_y = action->pos->old_tile.y;
        float new_tile_x = action->pos->new_tile.x;
        float new_tile_y = action->pos->new_tile.y;
        float directing_x = new_tile_x-old_tile_x;
        float directing_y = new_tile_y-old_tile_y;
        if (*current_state== ZERO_STAGE)
        {
            Action* beginning_action = action->queue->beginning_action;
            if (beginning_action !=NULL)
            {
                append_action_to_actions_map(game_data,beginning_action);
            }
            if (object_type == ENEMY_ASSET)
            {
                int enemy_index = action->object->object_index;
                Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                if (action_type[0] == MOVING)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->walk;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == ATTACK)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->attack;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == PREPARATION)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->preparation;
                    enemy->current_animation[0]->currentFrame =rand_num_within(0,1);
                    enemy->current_animation[0]->framesCounter = 0;
                    enemy->enemy_misc->activated = true;
                }
                else if (action_type[0] == FALL)
                {
                    //pr_int(444);
                    enemy->current_animation[0] = &enemy->enemy_animations->fall;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == CORPSE)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->corpse;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == BREATH)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                else if (action_type[0] == DIE)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->breathe;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                    int enemy_index = action->object->object_index;
                    Enemy* enemy = get_enemy_from_enemy_map(game_data,enemy_index);
                    int enemy_x = (int)enemy->enemy_position->position_tiles->pos_tiles.x;
                    int enemy_y = (int)enemy->enemy_position->position_tiles->pos_tiles.y;
                    items_drop(game_data,game_anim,enemy,(int)enemy_x,(int)enemy_y);
                    game_data->maps->cells_map->cells[enemy_x][enemy_y]->objects[2] = NULL;
                    game_data->maps->collision_map->grid[enemy_x][enemy_y] = 'f';
                    game_data->maps->enemy_map->index_map[enemy_x][enemy_y] = -1;
                    delete_from_enemy_map(game_data,enemy_index,ENEMY_QUEUE);
                    delete_from_anim_enemy_list_updater(game_data,game_anim,enemy);
                }
                else if (action_type[0] == RECEIVING_DAMAGE)
                {
                    enemy->current_animation[0] = &enemy->enemy_animations->receiving_damage;
                    enemy->current_animation[0]->currentFrame =0;
                    enemy->current_animation[0]->framesCounter = 0;
                }
                if (action_type[0] != DIE)
                enemy_animation_direction(directing_x,directing_y,enemy);
                if (action_type[0] == DIE)
                
                delete_from_enemy_map(game_data,enemy_index,ENEMY_MAP);
            }
            else if (object_type == PLAYER_ASSET)
            {
                if (action_type[0] == MOVING)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_walk_animation;
                }
                else if (action_type[0] == ATTACK)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_attack_animation;
                }
                else if (action_type[0] == MINE)
                {
                    game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_mine_animation;
                }
                player_animation_direction(directing_x,directing_y,game_data->player);
            }
            
        
            
            *current_state = FIRST_STAGE;
        }
        if (*current_state==FIRST_STAGE)
        {
            bool ending_flag_x = false;
            bool ending_flag_y = false;
            float speed = action->misc->speed;
            action->misc->current_fill+=speed;
            if (action->misc->current_fill <action->misc->max_fill)
            {
                
    
            }
            else
            {
                ending_flag_x = true;
            }
            
            
            if (ending_flag_x || ending_flag_y)
            {
                bool next_action_flag = false;
                Action* ending_action = action->queue->ending_action;
                if (ending_action !=NULL)
                {
                    if (object_type == PLAYER_ASSET)
                    {
                        if (action_type[0] == ATTACK)
                        {
                            player_attaks(game_data,game_anim,action->pos->new_tile.x,action->pos->new_tile.y);
                        }
                    }
                    else if (object_type == ENEMY_ASSET)
                    {
                        
                       
                    }
                    append_action_to_actions_map(game_data,ending_action);
                    next_action_flag = true;
                }

                if (!next_action_flag)
                {
                    if (object_type == ENEMY_ASSET)
                    {
                        if (action_type[0] == CORPSE)
                        {

                        }
                        else if (action_type[0] == DIE)
                        {
                            
                            
                        }
                        else
                        {
                             
                        }
                       
                        
                        
                    }
                    else if (object_type == PLAYER_ASSET)
                    {
                        game_data->player->current_animations->current_anim[0] = &game_data->player->player_anim->player_action_animation->player_breathe_animation;
                    }
                }
                
                action->misc->current_fill = action->misc->max_fill;
            }
        }
    }
    
}