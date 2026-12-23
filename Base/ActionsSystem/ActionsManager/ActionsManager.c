#include "ActionsManagerAPI.h"
#include "EnemyLogicEnumsTypes.h"
#include "ActionsEnumsTypes.h"
#include "AssetsAnimSpeedEnumsTypes.h"
#include "ActionsVars.h"
#include "AssetsLogicEnumsTypes.h"
#include "AssetsLogicVars.h"
#include "EnemyStruct.h"
#include "GameMainStruct.h"
#include "ActionStruct.h"
#include "GameMapsStruct.h"
#include <stddef.h>
#include "ActionStructursInitAPI.h"

#include "PlayerStruct.h"
#include "MiscScriptsAPI.h"
 #include "StructursStruct.h"
#include <stdio.h>
#include "ActionsUpdaterLogicAPI.h"
#include <stdbool.h>
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "LlistAPI.h"
#include "LlistStruct.h"
#include "PlayerStruct.h"
#include "GameVars.h"
#include "GameMiscStruct.h"
#include "GameAllEnumsVars.h"
#include "ActionStruct.h"
#include "FogLogicAPI.h"
#include "EnemyLogicAPI.h"
#include "EnemyMoveAPI.h"
#include "ActionsTilesLogicAPI.h"
#include "PlayerItemAPI.h"
#include "AnimationsLogicAPI.h"
 #include "ActionStructursInitAPI.h"

#include "ActionsUpdaterLogicAPI.h"
#include "ItemSpawnAPI.h"
#include "StructursStruct.h"
#include "MiscScriptsAPI.h"
#include "ActionsManagerAPI.h"

void actions_manager(MAIN* main,Vector2 new_pos)
{
    pr_int(111111);
    int old_tile_x = main->game_main->game_data->player->player_pos->position_tiles->pos_tiles.x;
    int old_tile_y = main->game_main->game_data->player->player_pos->position_tiles->pos_tiles.y;
    int new_tile_x = new_pos.x;
    int new_tile_y = new_pos.y;
    Player* player = main->game_main->game_data->player;
    Vector2 new_tile = {new_tile_x,new_tile_y};
    Vector2 old_tile = {old_tile_x,old_tile_y};
    GAME_DATA*game_data=main->game_main->game_data;
    char** map = game_data->maps->collision_map->grid;
    printf("%c",map[new_tile_x][new_tile_y]);
    if(player->action_manager==1)
    {
        if (map[new_tile_x][new_tile_y] == 'f')
        {

        }
        else if ((map[new_tile_x][new_tile_y] == 'w'))
        {

        }
        else if ((map[new_tile_x][new_tile_y] == 'b'))
        {
            
        }
        else if ((map[new_tile_x][new_tile_y] == 'r'))
        {
            
        }
        else if ((map[new_tile_x][new_tile_y] == 'm'))
        {
            main->game_main->game_data->player->player_stats->player_exp->experience_points-=30;
            pr_int(111111);
            int index = game_data->maps->enemy_map->index_map[new_tile_x][new_tile_y];
            Vector2 new_tile = {new_tile_x,new_tile_y};
            Vector2 old_tile = {old_tile_x,old_tile_y};
            Action* attack1 = create_action(MAIN_MAP,PLAYER_ASSET,-1,movement_forward_none,action_attack_none,END,ENEMY_ASSET,index,
            &game_data->player->player_pos->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,1,PLAYER_ATTACK_SPEED_ANIM);
            Action* moving1 = create_action(MAIN_MAP,PLAYER_ASSET,-1,movement_back_none,action_moving_none,END,-1,-1,
            &game_data->player->player_pos->position_pixels->pos_pixels,new_tile ,old_tile,PLAY_FULL_ANIM,2,PLAYER_WALK_SPEED_ANIM);
            attack1->queue->ending_action=moving1;

            Action* attack2 = create_action(MAIN_MAP,PLAYER_ASSET,-1,movement_forward_none,action_attack_none,END,ENEMY_ASSET,index,
            &game_data->player->player_pos->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,1,PLAYER_ATTACK_SPEED_ANIM);
            Action* moving2 = create_action(MAIN_MAP,PLAYER_ASSET,-1,movement_back_none,action_moving_none,END,-1,-1,
            &game_data->player->player_pos->position_pixels->pos_pixels,new_tile ,old_tile,PLAY_FULL_ANIM,2,PLAYER_WALK_SPEED_ANIM);
            moving1->queue->ending_action=attack2;
            attack2->queue->ending_action=moving2;
            
            append_action_to_actions_map(main,attack1);
        }
    }
    else if(player->action_manager==2)
    {
        if (map[new_tile_x][new_tile_y] == 'f')
        {
            main->game_main->game_data->player->player_stats->player_exp->experience_points-=15;
            Item* item = player_ground_check(main,new_tile_x,new_tile_y);
            if(item)
            {
                delete_from_item_anim_queue(main,item);
                delete_from_items_map(main,item);
            }
            map[old_tile_x][old_tile_y] = 'f';
            map[new_tile_x][new_tile_y] = 'p';

 

            Vector2 new_tile = {new_tile_x,new_tile_y};
            Vector2 old_tile = {old_tile_x,old_tile_y};
            game_data->player->player_pos->position_tiles->pos_tiles = new_tile;
            Action* moving = create_action(MAIN_MAP,PLAYER_ASSET,-1,movement_forward_none,action_moving_none,END,-1,-1,
            &game_data->player->player_pos->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,2,PLAYER_WALK_SPEED_ANIM);
            append_action_to_actions_map(main,moving);
        }
        else if ((map[new_tile_x][new_tile_y] == 'w'))
        {

        }
        else if ((map[new_tile_x][new_tile_y] == 'b'))
        {
            
        }
        else if ((map[new_tile_x][new_tile_y] == 'r'))
        {
            
        }
        else if ((map[new_tile_x][new_tile_y] == 'm'))
        {

        }
    }
    player->action_manager =0;
}
