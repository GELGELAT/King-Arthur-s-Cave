#include "PlayerMoveAPI.h"
#include "PlayerMoveAPI.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "EnemyStruct.h"
#include "EnemySpawnAPI.h"
#include "PlayerStruct.h"
#include "MiscScriptsAPI.h"
#include <stdint.h>
#include "LlistAPI.h"

void player_attaks(MAIN* main,int enemy_x, int enemy_y)
{

    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    
    EnemyMap* enemy_map = game_data->maps->enemy_map;
    int** id_map = enemy_map->index_map;
    int current_enemy_id = id_map[enemy_x][enemy_y];
    Enemy* current_enemy = llist_find(game_data->maps->enemy_map->enemy_map,
                        enemy_map_match_id,(void*)(intptr_t)current_enemy_id);
    
    Player* player = game_data->player;
    int player_damage = rand_num_within(player->player_stats->player_characteristics->min_physical_damage,player->player_stats->player_characteristics->max_physical_damage);
    
    int enemy_heals = current_enemy->enemy_characteristics->heal_points;
    pr_int_with_text(current_enemy->enemy_characteristics->heal_points,"enemy hp");
    int enemy_def = current_enemy->enemy_characteristics->defense;
    int damage_after_def = player_damage - enemy_def;
    if (damage_after_def < 0)
    {
        damage_after_def =0;
    }
    current_enemy->enemy_characteristics->heal_points = enemy_heals - damage_after_def;
    pr_int_with_text(current_enemy->enemy_characteristics->heal_points,"enemy hp");
    
}