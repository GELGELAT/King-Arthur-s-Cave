#include "EnemyMoveAPI.h"
#include "LlistType.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "EnemyPathEnumsTypes.h"
#include "EnemyStruct.h"
#include "EnemyLogicEnumsTypes.h"
#include "AssetsLogicVars.h"
#include "PlayerStruct.h"
#include "ActionsEnumsTypes.h"
#include "AssetsLogicEnumsTypes.h"
#include "ActionsVars.h"
#include "AssetsAnimSpeedEnumsTypes.h"
#include "ActionStruct.h"
#include <stddef.h>
#include "LlistAPI.h"
#include "EnemyPathAPI.h"
#include "MiscScriptsAPI.h"
#include "ZombieChickenLogicAPI.h"
#include "ZombieArmLogicAPI.h"
#include "ZombieLogicAPI.h"
 #include "ActionStructursInitAPI.h"

#include "ActionsUpdaterLogicAPI.h"
#include "EnemyMiscAPI.h"
#include "AllocatorAPI.h"

#include "GUIMenusLogicAPI.h"

void enemies_moving(MAIN* main)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* enemy_move_queue = game_data->maps->enemy_map->move_queue;
    llist_activate(enemy_move_queue,enemy_moving,main,NULL);

}

void enemy_moving(void* enemy_,void *main_, void *ctx_)
{
    MAIN* main=(GAME_DATA*)main_;

    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    Enemy* enemy = (Enemy*)enemy_;
    
    //GAME_ANIM*game_anim=(GAME_ANIM*)game_anim_;
    Allocator* alloc_path = create_alloc(1024*1024);
    int** id_map = game_data->maps->enemy_map->index_map;
    CellsMap* objecta_map = game_data->maps->cells_map;
    char** col_map = game_data->maps->collision_map->grid;
    Vector2* persecution_path = path_finding(alloc_path,main,enemy,PERSECUTION_MODE);
    Vector2* search_path = path_finding(alloc_path,main,enemy,SEARCH_MODE);
    Vector2* path = persecution_path;

    
    for (int i = 0;i<enemy->enemy_misc->path_len+1;i++)
    {
       
        if ((int)persecution_path[i].x ==-1 || (int)persecution_path[i].y==-1)
        {
            break;
        }
       
        if (game_data->maps->collision_map->grid[(int)persecution_path[i].x][(int)persecution_path[i].y]=='m')
        {
            
            if (vectors_comparison(search_path[0],(Vector2){-1,-1}))
            {
                path = persecution_path;
                break;
            }
            else
            {
                
                path = search_path;
                break;
            }
        }
    }
    if (enemy->enemy_animations->skin == CHICKEN_ZOMBIE && enemy->enemy_main->name == enemy_texturs[0])
    {
        bool move = chicken_zombie_dobble_move(main,enemy,path);
        if (move)
        {
            destroy_allocator(alloc_path);
            return;
        }
        
    }
    
    else if (enemy->enemy_animations->skin == ARM_ZOMBIE && enemy->enemy_main->name == enemy_texturs[0])
    {
        bool move = arm_zombie_jump_move(main,enemy,path);
        if (move)
        {
            destroy_allocator(alloc_path);
            return;
        }
        
    }
    else if (enemy->enemy_animations->skin == RESETTER_ZOMBIE && enemy->enemy_main->name == enemy_texturs[2])
    {
        bool move = zombie_revival_move(main,enemy,path);
        if (move)
        {
            //pr_int(444);
            destroy_allocator(alloc_path);
            return;
        }
        
    }
    if (vectors_comparison(path[0],(Vector2){-1,-1}))
    {
        
    }
    else if (vectors_comparison(path[0],game_data->player->player_pos->position_tiles->pos_tiles) == 1)
    {
        int old_tile_x = enemy->enemy_position->position_tiles->pos_tiles.x;
        int old_tile_y = enemy->enemy_position->position_tiles->pos_tiles.y;
        int new_tile_x = path[0].x;
        int new_tile_y = path[0].y;
        Vector2 new_tile = {new_tile_x,new_tile_y};
        Vector2 old_tile = {old_tile_x,old_tile_y};
        
        if (enemy->enemy_main->name == enemy_texturs[3])
        {
            Action* attack1 = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_forward_none,action_attack_none,END,-1,-1,
            &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,1,ENEMY_ATTACK_SPEED_ANIM-2);
            
            Action* moving1 = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_back_none,action_moving_none,END,-1,-1,
            &enemy->enemy_position->position_pixels->pos_pixels,new_tile ,old_tile,PLAY_FULL_ANIM,2,ENEMY_WALK_SPEED_ANIM);
            attack1->queue->ending_action=moving1;

            append_action_to_actions_map(main,attack1);
        }
        else
        {
            Action* attack1 = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_forward_none,action_attack_punch,END,-1,-1,
            &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,1,ENEMY_ATTACK_SPEED_ANIM);
            
            Action* moving1 = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_back_none,action_moving_none,END,-1,-1,
            &enemy->enemy_position->position_pixels->pos_pixels,new_tile ,old_tile,PLAY_FULL_ANIM,2,ENEMY_WALK_SPEED_ANIM);
            attack1->queue->ending_action=moving1;

            append_action_to_actions_map(main,attack1);
        }
        
        
        //enemy_attack(main,enemy);
        
    }
    else if (game_data->maps->collision_map->grid[(int)path[0].x][(int)path[0].y]=='m')
    {
        
        if (enemy->enemy_animations->skin == CHICKEN_ZOMBIE || enemy->enemy_animations->skin == ARM_ZOMBIE)
        {
            plus_to_stamina(enemy);
        }
    }
    else
    {
        //enemy->current_animation = &enemy->enemy_animations->walk;
        //pr_int(enemy->current_animation->texture.id);
        int old_x = enemy->enemy_position->position_tiles->pos_tiles.x;
        int old_y = enemy->enemy_position->position_tiles->pos_tiles.y;
        int new_x = path[0].x;
        int new_y = path[0].y;

        col_map[old_x][old_y] = 'f';
        col_map[new_x][new_y] = 'm';


        objecta_map->cells[old_x][old_y]->objects[2] = NULL;
        objecta_map->cells[new_x][new_y]->objects[2] = enemy->enemy_main->name;
        enemy->enemy_position->position_tiles->pos_tiles = path[0];
        int cur_id = id_map[old_x][old_y];
        id_map[old_x][old_y] = -1;
        id_map[new_x][new_y] = cur_id;
        Vector2 old_tile = {(float)old_x,(float)old_y};
        Vector2 new_tile = {(float)new_x,(float)new_y};
        //pr_int(enemy->enemy_main->index);
        Action* moving = create_action(MAIN_MAP,ENEMY_ASSET,enemy->enemy_main->index,movement_forward_none,action_moving_none,END,-1,-1,
                &enemy->enemy_position->position_pixels->pos_pixels,old_tile,new_tile,PLAY_FULL_ANIM,2,ENEMY_WALK_SPEED_ANIM);
        append_action_to_actions_map(main,moving);

    }
    destroy_allocator(alloc_path);
    //print_vector_arr(path,game_data->maps->enemy_map->enemy_map[0]->path_len);
    
}

void enemy_attack(MAIN* main,Enemy* enemy)
{
    //enemy->current_animation[0] = &enemy->enemy_animations->attack;
    //pr_int(enemy->current_animation->currentFrame);
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    
    pr_int_with_text(game_data->player->player_stats->player_characteristics->heal_points,"player hp");

    int enemy_damage = rand_num_within(enemy->enemy_characteristics->min_physical_damage,enemy->enemy_characteristics->max_physical_damage);
    int player_heals = game_data->player->player_stats->player_characteristics->heal_points;
    int player_def = game_data->player->player_stats->player_characteristics->defense;
    int damage_after_def = enemy_damage - player_def;
    if (damage_after_def < 0)
    {
        damage_after_def =0;
    }
    game_data->player->player_stats->player_characteristics->heal_points = player_heals - damage_after_def;
    if(game_data->player->player_stats->player_characteristics->heal_points<=0)
    {
            gui_menu_open(main,MENU_DIED,true,PAUSE_MODE);

    }
    pr_int_with_text(game_data->player->player_stats->player_characteristics->heal_points,"player hp");
    //enemy->current_animation[0] = &enemy->enemy_animations->breathe;

}
void enemy_fast_attack(MAIN* main,Enemy* enemy_attacker,Enemy* enemy_accepting)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    //enemy->current_animation[0] = &enemy->enemy_animations->attack;
    //pr_int(enemy->current_animation->currentFrame);
    if (enemy_accepting != NULL)
    {
        
        int enemy_damage = rand_num_within(enemy_attacker->enemy_characteristics->fast_min_physical_damage,enemy_attacker->enemy_characteristics->fast_max_physical_damage);
        
        int enemy_heals = enemy_accepting->enemy_characteristics->heal_points;
        int enemy_def = enemy_accepting->enemy_characteristics->defense;
        int damage_after_def = enemy_damage - enemy_def;
        if (damage_after_def <= 0)
        {
            damage_after_def =1;
        }
        enemy_accepting->enemy_characteristics->heal_points = enemy_heals - damage_after_def;
        //enemy_life_check(main,game_anim,enemy_accepting,enemy_accepting->enemy_position->position_tiles->pos_tiles.x,enemy_accepting->enemy_position->position_tiles->pos_tiles.y);
    }
    else
    {
        pr_int_with_text(game_data->player->player_stats->player_characteristics->heal_points,"player hp");

        int enemy_damage = rand_num_within(enemy_attacker->enemy_characteristics->fast_min_physical_damage,enemy_attacker->enemy_characteristics->fast_max_physical_damage);
        int player_heals = game_data->player->player_stats->player_characteristics->heal_points;
        int player_def = game_data->player->player_stats->player_characteristics->defense;
        int damage_after_def = enemy_damage - player_def;
        if (damage_after_def < 0)
        {
            damage_after_def =0;
        }
        game_data->player->player_stats->player_characteristics->heal_points = player_heals - damage_after_def;
        pr_int_with_text(game_data->player->player_stats->player_characteristics->heal_points,"player hp");
    }
    
    

}