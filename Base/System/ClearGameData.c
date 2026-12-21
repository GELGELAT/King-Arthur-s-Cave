#include "ClearGameDataAPI.h"

#include "GameMainStruct.h"

#include "PlayerStruct.h"
#include "GameMiscStruct.h"
#include "GameMapsStruct.h"
#include "AllocatorStruct.h"


#include "AllocatorAPI.h"
#include "LlistAPI.h"

#include "ActionsMiscAPI.h"
#include "EnemySpawnAPI.h"
#include "ItemSpawnAPI.h"

void clear_all_data_anim(void* main_)
{
    MAIN* main = (MAIN*)main_;
    ///игрок очистен 
    ///misc очистен 
    ///actins_map очищен cells_map очищен collision_map очищен enemy_map очищен fog_map items_map очищен
    /// аллокаторы очищен
    GAME_DATA* game_data = main->game_main->game_data;
    GAME_ANIM* game_anim = main->game_main->game_anim;
    
    destroy_allocator(game_data->player->alloc);
    destroy_allocator(game_data->misc->path->alloc);
    llist_destroy_manager(game_data->maps->actins_map->actions_main_queue,action_deleter);
    llist_destroy_manager(game_data->maps->actins_map->actions_effects_queue,action_deleter);
    destroy_allocator(game_data->maps->actins_map->alloc);
    destroy_allocator(game_data->maps->cells_map->alloc);
    destroy_allocator(game_data->maps->collision_map->alloc);
    llist_destroy_manager(game_data->maps->enemy_map->move_queue,NULL);
    llist_destroy_manager(game_data->maps->enemy_map->enemy_map,enemy_deleter);
    destroy_allocator(game_data->maps->enemy_map->alloc);
    destroy_allocator(game_data->maps->fog_map->alloc);
    llist_destroy_manager(game_data->maps->items_map->items_map,item_deleter);
    destroy_allocator(game_data->maps->items_map->alloc);
    destroy_allocator(game_data->allocators->alloc_data);
    destroy_allocator(game_data->allocators->alloc_misc);
    destroy_allocator(game_data->allocators->alloc_struct);
    
    
}