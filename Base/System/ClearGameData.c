#include "ClearGameDataAPI.h"

#include "GameMainStruct.h"

#include "PlayerStruct.h"
#include "GameMiscStruct.h"
#include "GameMapsStruct.h"
#include "AllocatorStruct.h"
#include "TexturStruct.h"


#include "AllocatorAPI.h"
#include "LlistAPI.h"

#include "ActionsMiscAPI.h"
#include "EnemySpawnAPI.h"
#include "ItemSpawnAPI.h"
#include "VoidAnimWorkAPI.h"
void clear_all_data_anim(void* main_)
{
    MAIN* main = (MAIN*)main_;
    main->is_game_create = false;
    main->is_game_init=false;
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
        
    ///выгрузили текстуры список анимаций очистили 
    
    llist_destroy_manager(game_anim->maps->animation_main_map->anim_main_map,vanim_deleter_main_anim);
    
    UnloadTexture(game_anim->texturs->items_texturs->misc_texturs->coins_texturs->coins);
    UnloadTexture(game_anim->texturs->items_texturs->misc_texturs->exps_texturs->exps);
    UnloadTexture(game_anim->texturs->items_texturs->misc_texturs->heals_texturs->heals);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->armors_texturs->armors);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->swords_texturs->swords);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->helmets_texturs->helmets);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->armors_texturs->armors_no_lines);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->swords_texturs->swords_no_lines);
    UnloadTexture(game_anim->texturs->items_texturs->equipment_texturs->helmets_texturs->helmets_no_lines);
    UnloadTexture(game_anim->texturs->enemies_texturs->skeleton_enemies_textur->skeleton_texturs);
    UnloadTexture(game_anim->texturs->enemies_texturs->arm_enemies_textur->arm_0_texturs);
    UnloadTexture(game_anim->texturs->enemies_texturs->arm_enemies_textur->arm_1_texturs);
    UnloadTexture(game_anim->texturs->enemies_texturs->zombie_enemies_textur->zombie_texturs);
    UnloadTexture(game_anim->texturs->enemies_texturs->knight_zombie_enemies_textur->knight_zombie_texturs);
    UnloadTexture(game_anim->texturs->player_texturs->player_human->human_textur);
    UnloadTexture(game_anim->texturs->player_texturs->heads_texturs);
    UnloadTexture(game_anim->texturs->world_texturs->tiles_texturs->wall_texturs->ground_wall);
    UnloadTexture(game_anim->texturs->world_texturs->tiles_texturs->floor_texturs->ground_floor );
    UnloadTexture(game_anim->texturs->world_texturs->tiles_texturs->action_tiles_texturs->tiles_backlight);
    UnloadTexture( game_anim->texturs->world_texturs->tiles_texturs->action_tiles_texturs->tiles_backlight_glow_effect);
    UnloadTexture(game_anim->texturs->world_texturs->tiles_texturs->action_tiles_texturs->tiles_backlight_line );
    UnloadTexture(game_anim->texturs->effects_texturs->weapon_effects->weapon_attacks);
    destroy_allocator(game_anim->anim_alloc);
    destroy_allocator(game_anim->alloc_struct);
    destroy_allocator(game_data->alloc);
    destroy_allocator(game_anim->alloc);
}