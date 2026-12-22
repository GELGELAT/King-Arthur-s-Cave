#include "PlayerItemAPI.h"
#include <stdlib.h>
#include "GameMapsStruct.h"
#include "GameMainStruct.h"
#include "ItemStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include "PlayerStruct.h"
#include "ItemSpawnAPI.h"
#include "AnimationsInitAPI.h"
#include "PlayerEquipmentAPI.h"
#include "TextursLogicAPI.h"
#include "MiscScriptsAPI.h"

Item* player_ground_check(MAIN* main,int new_x,int new_y)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    Item* item =NULL;
    CellsMap* objects_map =game_data->maps->cells_map;
    int** items_indices = game_data->maps->items_map->index_map;
    
    if (items_indices[new_x][new_y] != -1)
    {
         item = take_item(main,items_indices[new_x][new_y]);
    }
    if (item)
    {
        objects_map->cells[new_x][new_y]->objects[1] = NULL;
        items_indices[new_x][new_y] = -1;
        return item;
    }
    return NULL;    
}

Item* take_item(MAIN* main,int index)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;

    Player* player = game_data->player;
    Item* item = item_get_by_index(main,index);
    char* item_type = item->item_main->name;
    for (int i = 0; i<4;i++)
    {
        if(item_type == textur(ARMOR_CHEST_ASSET,i))
        {
            if (player->player_stats->player_equipment_tier->armor_tier < i+1) 
            {
                player->player_stats->player_equipment_tier->armor_tier = i+1;
                apply_equipment(main,player,ARMOR_CHEST_ASSET,i);
                return item;
            }
            return NULL;
        }
        else if(item_type == textur(WEAPON_ASSET,i))
        {
            if (player->player_stats->player_equipment_tier->sword_tier < i+1)
            {
                player->player_stats->player_equipment_tier->sword_tier = i+1;
                apply_equipment(main,player,WEAPON_ASSET,i);
                return item;
            }
            return NULL;
        }
        else if(item_type == textur(HELMET_ASSET,i))
        {
            if (player->player_stats->player_equipment_tier->HELMET_tier < i+1)
            {
                player->player_stats->player_equipment_tier->HELMET_tier = i+1;
                apply_equipment(main,player,HELMET_ASSET,i);
                return item;
            }
            return NULL;
        }
    }
    for (int i = 0; i<2;i++)
    {
        if(item_type == textur(COINS_ASSET,i))
        {
            game_data->player->player_stats->player_coins->coins +=item->item_main->value;
            pr_int(game_data->player->player_stats->player_coins->coins);
            return item;

        }
        else if(item_type == textur(HEALS_ASSET,i))
        {
            game_data->player->player_stats->player_characteristics->heal_points +=item->item_main->value;
            pr_int(game_data->player->player_stats->player_characteristics->heal_points);
            return item;

        }
        else if(item_type == textur(EXP_ASSET,i))
        {
            game_data->player->player_stats->player_exp->experience_points +=item->item_main->value;
            pr_int_with_text(game_data->player->player_stats->player_exp->experience_points,"cur_exp");
            
            return item;

        }

    }
    return NULL;
}
