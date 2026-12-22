#include "EnemyMiscAPI.h"
#include "EnemyStruct.h"
#include <stddef.h>
#include "EnemyLogicEnumsTypes.h"
#include "ActionsEnumsTypes.h"
#include "AssetsLogicEnumsTypes.h"
#include "ActionsVars.h"
#include "AssetsAnimSpeedEnumsTypes.h"
#include "ActionStruct.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "EnemyVars.h"
#include "EnemySpawnAPI.h"
#include "ZombieLogicAPI.h"
 #include "ActionStructursInitAPI.h"

#include "ActionsUpdaterLogicAPI.h"
#include "ItemMiscAPI.h"
#include "MiscScriptsAPI.h"
#include "LlistAPI.h"
#include "TextursLogicAPI.h"

void plus_to_stamina(Enemy* enemy)
{
    int* cur_stam = &enemy->enemy_characteristics->enemy_stamina->stamina;
    int max_stam = enemy->enemy_characteristics->enemy_stamina->max_stamina;
    int plus_stum = enemy->enemy_characteristics->enemy_stamina->stamina_regeneration;
    *cur_stam +=plus_stum;
    if (*cur_stam > max_stam)
    {
        *cur_stam = max_stam;
    }

}

void enemy_life_check(MAIN* main,Enemy* enemy) 
{
    if ( enemy == NULL || enemy->enemy_main->live == 0)
    {
        return;
    }
    
    if ( enemy->enemy_characteristics->heal_points<=0)
    {
        enemy->enemy_characteristics->heal_points=0;
        if (revival_check(main,enemy))
        {
            
            return;
        }
        enemy->enemy_main->live = ENEMY_STATE_DIED;
        
        Vector2 new_tile = {enemy->enemy_position->position_tiles->pos_tiles.x,enemy->enemy_position->position_tiles->pos_tiles.y};
        Vector2 old_tile = {enemy->enemy_position->position_tiles->pos_tiles.x,enemy->enemy_position->position_tiles->pos_tiles.y};
        Action* fall = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_without_moving_none,action_fall_die,DURING,-1,-1,
        &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,1,ENEMY_FALL_DIE_SPEED_ANIM);
        Action* corpse = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_without_moving_none,action_corpse_die,DURING,-1,-1,
        &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,ENEMY_CORPSE_FALLING_TIME_ANIM,1,1);
        Action* die = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_without_moving_none,action_die_die,START,-1,-1,
        &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,MOMENTAL_SPEED_ANIM,1,1);
        fall->queue->ending_action =corpse;
        corpse->queue->ending_action =die;
        append_action_to_actions_map(main,fall);
        /*
        pr_int(enemy->enemy_main->index);
        game_data->maps->cells_map->cells[enemy_x][enemy_y]->objects[2] = NULL;
        game_data->maps->collision_map->grid[enemy_x][enemy_y] = 'f';
        game_data->maps->enemy_map->index_map[enemy_x][enemy_y] = -1;
        items_drop(main,game_anim,enemy,(int)enemy_x,(int)enemy_y);
        */

    }
}
int list_drop[4][2] ={{1,0},{1,0},{2,0},{0,1}};
void items_drop(MAIN* main,Enemy* enemy,int enemy_x,int enemy_y)
{
    for (int i = 0;i<4;i++)
    {
        if (enemy->enemy_main->name == textur(ENEMY_ASSET,i))
        {
            for (int j = 0;j<2;j++)
            {
                for (int k = 0;k<list_drop[i][j];k++)
                {
                    item_throw(main,textur(EXP_ASSET,j), enemy_x, enemy_y);
                }
            }
            
        }
    }
    

}

void enemies_rand_spawn(MAIN* main)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    bool pos_find = false;
    size_t iter_find = 0;
    int pos_x,pos_y;
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    Vector2 rand_pos;
    char** col_map = game_data->maps->collision_map->grid;
    //int enemies_amount[4][4] = {{3,2,1,0},{2,3,1,0},{0,2,3,1},{0,0,2,3}};
    int enemies_amount[4][4] = {{10,20,5,10},{0,20,10,5},{0,10,5,2},{5,20,0,0}};
    float enemies_spawn_zones[4][2] = {{0,0.15},{0.15,0.1},{0.25,0.1},{0.35}};
    int mode[] = {0,0,0,1};
    for (int i =0;i<4;i++)
    {
        for (int j =0;j<4;j++)
        {
            for (int k =0;k <enemies_amount[i][j];k++)
            {
                while (!pos_find && iter_find <=10000)
                {
                    rand_pos = rand_pos_within(tilesX,tilesY,enemies_spawn_zones[i][1],enemies_spawn_zones[i][0],mode[i]);
                    pos_x = rand_pos.x;
                    pos_y = rand_pos.y;
                                        iter_find++;

                    if (col_map[pos_x][pos_y] != 'w' &&col_map[pos_x][pos_y] != 'r' && col_map[pos_x][pos_y] != 's' && col_map[pos_x][pos_y] != 'p'&& col_map[pos_x][pos_y] != 'b')
                    {
                        pos_find = true;
                        iter_find=0;
                    }
                }
                if(iter_find>10000)
                {
                    iter_find=0;
                    pos_find = false;
                    continue;
                }
                int skin = rand_num_within(0,1);
                
                spawn_enemy(main,pos_x,pos_y,enemy_indexes,j,skin);
                pos_find = false;
            }
            
            
            
        }
    }
}
Enemy* get_enemy_from_enemy_map(MAIN* main, int enemy_index)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    if (enemy_index == -1)
    {
        return NULL;
    }
    return llist_find(game_data->maps->enemy_map->enemy_map,enemy_map_match_id,
        (void*)(intptr_t)enemy_index);
}