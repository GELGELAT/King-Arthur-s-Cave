#include "ItemMiscAPI.h"
#include "AssetsLogicVars.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "PlayerStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include <stddef.h>
#include "MiscScriptsAPI.h"
#include "PlayerItemAPI.h"
#include "AnimationsLogicAPI.h"
#include "ItemSpawnAPI.h"
#include <stdlib.h>
#include "TextursLogicAPI.h"

int coins_value[3][2]={{1,3},{4,10},{3,4}};
int heals_value[3][2] = {{10,20},{40,50},{3,4}};
int experience_value[3][2]={{10,20},{40,50},{3,4}};
char** thing[3] = {coins_texturs,heals_texturs,experience_texturs};
int (*thing_value[3])[2] ={coins_value,heals_value,experience_value};

void item_throw(MAIN* main,char* item_type,int start_x,int start_y)
{
    GAME_DATA*game_data=main->game_main->game_data;


    char** col_map = game_data->maps->collision_map->grid;
    int** items_map = game_data->maps->items_map->index_map;
    Vector2 info[8] ={0};
    int tail=0; 
    int dx[] = {0,1,1,1,0,-1,-1,-1};
    int dy[] = {-1,-1,0,1,1,1,0,-1};
    for (int i = 0;i<8;i++)
    {
        int new_x = start_x +dx[i];
        int new_y = start_y +dy[i];
        if (col_map[new_x][new_y] != 'w'&& items_map[new_x][new_y]==-1)
        {
            info[tail] = (Vector2){new_x,new_y};
            tail+=1;
        }
    }
    if (tail==0)
    {
        return;
    }
    Vector2 finded_pos = info[rand_num_within(0,tail-1)];

    if (vectors_comparison(finded_pos,game_data->player->player_pos->position_tiles->pos_tiles))
    {
        spawn_item(main,finded_pos.x,finded_pos.y,item_type);
        Item* item = player_ground_check(main,finded_pos.x,finded_pos.y);
        delete_from_item_anim_queue(main,item);
        delete_from_items_map(main,item);
    }
    else
    {
        spawn_item(main,finded_pos.x,finded_pos.y,item_type);
    }
    
}


int determine_value(char* item_type)
{
    for (int i = 0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if (item_type == thing[i][j])
            {
                return rand_num_within(thing_value[i][j][0],thing_value[i][j][1]);
            }
        }
    }
    return -1;
}

int* get_item_type_textur_type(char* item_type)
{
    for(int i =0;i<4;i++)
    {
        if (item_type==experience_texturs[i])
        {
            int* item_info = malloc(sizeof(int)*2);
            item_info[0] = EXP_ASSET;
            item_info[1] = i;
            return item_info;
        }
        else if (item_type==heals_texturs[i])
        {
            int* item_info = malloc(sizeof(int)*2);
            item_info[0] = HEALS_ASSET;
            item_info[1] = i;
            return item_info;
        }
        else if (item_type==armor_chest_texturs[i])
        {
            int* item_info = malloc(sizeof(int)*2);
            item_info[0] = ARMOR_CHEST_ASSET;
            item_info[1] = i;
            return item_info;
        }
        else if (item_type==weapon_texturs[i])
        {
            int* item_info = malloc(sizeof(int)*2);
            item_info[0] = WEAPON_ASSET;
            item_info[1] = i;
            return item_info;
        }
        else if (item_type==HELMET_texturs[i])
        {
            int* item_info = malloc(sizeof(int)*2);
            item_info[0] = HELMET_ASSET;
            item_info[1] = i;
            return item_info;
        }
    }
    return NULL;
}

void equipments_rand_spawn(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;


    CellsMap* map =game_data->maps->cells_map;
    bool pos_find = false;
    int pos_x,pos_y;
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    Vector2 rand_pos;
    char** col_map = game_data->maps->collision_map->grid;
    int items_amount[4][3][4] = {{{2,2,1,2},{2,2,1,2},{2,2,1,2}},{{1,1,2,0},{1,1,2,0},{1,1,2,0}},{{2,2,0,0},{2,2,0,0},{2,2,0,0}},{{2,0,0,0},{2,0,0,0},{2,0,0,0}}};
    char** items_type[3] ={armor_chest_texturs,weapon_texturs,HELMET_texturs};
    float items_spawn_zones[4][2] = {{0,0.15},{0.15,0.1},{0.25,0.1},{0.35}};
    int mode[] = {0,0,0,1};
    for (int i =0;i<4;i++)
    {
        for (int j =0;j<3;j++)
        {
            for (int k =0;k <4;k++)
            {
                
                for (int p = 0; p<items_amount[i][j][k];p++)
                {
                    while (!pos_find)
                    {
                        rand_pos = rand_pos_within(tilesX,tilesY,items_spawn_zones[i][1],items_spawn_zones[i][0],mode[i]);
                        pos_x = rand_pos.x;
                        pos_y = rand_pos.y;
                        if (col_map[pos_x][pos_y] != 'w'&&col_map[pos_x][pos_y] != 'p'&& col_map[pos_x][pos_y] != 'b')
                        {
                            if (col_map[pos_x][pos_y] == 'w')
                            {
                                col_map[pos_x][pos_y] = 'f';
                                map->cells[pos_x][pos_y]->objects[0] = textur(FLOOR_ASSET,-1);
                            }
                            pos_find = true;
                        }
                        
                        
                    }
                    char** item_type = items_type[j];
                    spawn_item(main,pos_x,pos_y,item_type[k]);
                    
                    pos_find = false;
                }
                
            }
            
            
            
        }
    }
}
void food_rand_spawn(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;


    CellsMap* map =game_data->maps->cells_map;
    bool pos_find = false;
    int pos_x,pos_y;
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    Vector2 rand_pos;
    char** col_map = game_data->maps->collision_map->grid;
    int items_amount[4][2][3] = {{{2,2,1},{2,2,1}},{{1,1,2},{1,1,2}},{{2,2,0},{5,4,3}},{{3,2,0},{5,4,3}}};
    char** items_type[2] ={coins_texturs,heals_texturs};
    float items_spawn_zones[4][2] = {{0,0.15},{0.15,0.1},{0.25,0.1},{0.35}};
    int mode[] = {0,0,0,1};
    for (int i =0;i<4;i++)
    {
        for (int j =0;j<2;j++)
        {
            for (int k =0;k <3;k++)
            {
                
                for (int p = 0; p<items_amount[i][j][k];p++)
                {
                    while (!pos_find)
                    {
                        rand_pos = rand_pos_within(tilesX,tilesY,items_spawn_zones[i][1],items_spawn_zones[i][0],mode[i]);
                        pos_x = rand_pos.x;
                        pos_y = rand_pos.y;
                        if (col_map[pos_x][pos_y] != 'w'&&col_map[pos_x][pos_y] != 'p'&& col_map[pos_x][pos_y] != 'b')
                        {
                            if (col_map[pos_x][pos_y] == 'w')
                            {
                                col_map[pos_x][pos_y] = 'f';
                                map->cells[pos_x][pos_y]->objects[0] = textur(FLOOR_ASSET,-1);
                            }
                            pos_find = true;
                        }
                        
                        
                    }
                    char** item_type = items_type[j];
                    spawn_item(main,pos_x,pos_y,item_type[k]);
                    
                    pos_find = false;
                }
                
            }
            
            
            
        }
    }
}