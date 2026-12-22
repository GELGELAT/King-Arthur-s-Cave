#include "EnemySpawnAPI.h"

#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "EnemyStruct.h"
#include "EnemyVars.h"
#include "EnemyLogicEnumsTypes.h"
#include "AssetsLogicEnumsTypes.h"
#include "AllocatorAPI.h"
#include "MiscScriptsAPI.h"
#include "TextursLogicAPI.h"
#include "LlistAPI.h"
#include "AnimationsLogicAPI.h"

void spawn_enemy(MAIN* main,int pos_x, int pos_y,int enemy_index, int enemy_type,int skin) //поставить в колизии s и в обьекты имя и в индексы индекс
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    char** colis_map = game_data->maps->collision_map->grid;
    colis_map[pos_x][pos_y] = 's';
    

    int** index_map = game_data->maps->enemy_map->index_map;
    index_map[pos_x][pos_y] = enemy_index;
    

    Enemy* enemy = create_enemy(main,enemy_index,enemy_type,pos_x,pos_y,skin); 
    
    append_enemy_to_queue(main,enemy,ENEMY_MAP);
    
    CellsMap* objects_map = game_data->maps->cells_map;
    objects_map->cells[pos_x][pos_y]->objects[2] = enemy->enemy_main->name;
    enemy_indexes +=1;
    //print_int_map(game_data,index_map);
    //correctness_index_map_check(game_data,index_map);
}

int enemy_damage[4][2] = {{5,10},{10,15},{15,20},{20,25}};
int enemy_heal_points[4] = {20,30,40,50};
int enemy_defens[4] = {2,3,4,5};



Enemy* create_enemy(MAIN* main,int enemy_indexes,int enemy_type,int start_posX,int start_posY,int skin)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    Allocator*alloc = create_alloc(sizeof(Enemy)
    +sizeof(EnemyMisc)+sizeof(EnemyMain)+sizeof(EnemyStats)+sizeof(EnemyCharacteristics)+sizeof(EnemyPos)
    +sizeof(EnemyTilesPos)+sizeof(EnemyPixelsPos)+sizeof(EnemyAnimations)
    +sizeof(Animation*)+sizeof(EnemyStamina)+sizeof(EnemyAnimationsEffects)+sizeof(EnemyAnimationsInfo)
    +sizeof(Animation*)+sizeof(EnemyCurrentEffects)+sizeof(Allocator*));

    Enemy* enemy = alloc_alloc(alloc,sizeof(Enemy));
    enemy->alloc=alloc;
    EnemyMisc* enemy_misc = alloc_alloc(alloc,sizeof(EnemyMisc));
    
    EnemyMain* enemy_main = alloc_alloc(alloc,sizeof(EnemyMain));
    EnemyStats* enemy_stats = alloc_alloc(alloc,sizeof(EnemyStats));
    EnemyCharacteristics* enemy_characteristics = alloc_alloc(alloc,sizeof(EnemyCharacteristics));
    EnemyPos* enemy_position = alloc_alloc(alloc,sizeof(EnemyPos));
    EnemyTilesPos* position_tiles = alloc_alloc(alloc,sizeof(EnemyTilesPos));
    EnemyPixelsPos* position_pixels = alloc_alloc(alloc,sizeof(EnemyPixelsPos));
    EnemyAnimations* enemy_animations = alloc_alloc(alloc,sizeof(EnemyAnimations));
    Animation** current_animations = alloc_alloc(alloc,sizeof(Animation*));
    EnemyStamina* enemy_stamina = alloc_alloc(alloc,sizeof(EnemyStamina));
    
    enemy->enemy_characteristics = enemy_characteristics;
    enemy->enemy_main =enemy_main;
    enemy->enemy_main->enemy_stats = enemy_stats;
    
    enemy->enemy_misc =enemy_misc;
    enemy->enemy_misc->activated = false;
    enemy->enemy_position = enemy_position;
    enemy->enemy_position->position_tiles = position_tiles;
    enemy->enemy_position->position_pixels = position_pixels;
    enemy->enemy_misc->activated = false; 
    enemy->enemy_main->index = enemy_indexes;
    enemy->enemy_animations = enemy_animations;
    enemy->current_animation = current_animations;
    enemy->enemy_characteristics->enemy_stamina = enemy_stamina;
    enemy->enemy_main->live = 1;
    EnemyAnimationsEffects * enemy_animations_effects = alloc_alloc(alloc,sizeof(EnemyAnimationsEffects ));
    enemy->enemy_animations_effects=enemy_animations_effects;
    EnemyAnimationsInfo  * effect_attack = alloc_alloc(alloc,sizeof(EnemyAnimationsInfo  ));
    enemy->enemy_animations_effects->effect_attack =effect_attack;
    Animation** current_attack_animation = alloc_alloc(alloc,sizeof(Animation*));
    enemy->enemy_animations_effects->effect_attack->anim = game_anim->animations->enemies_animation->attack_enemies_animation;
    EnemyCurrentEffects   * enemy_current_effects = alloc_alloc(alloc,sizeof(EnemyCurrentEffects   ));
    enemy->enemy_current_effects =enemy_current_effects;
    enemy->enemy_current_effects->current_attack_animation=current_attack_animation;
    enemy->enemy_current_effects->current_attack_animation[0] = NULL;
    enemy->enemy_animations_effects->effect_attack->size_x=64;
    enemy->enemy_animations_effects->effect_attack->size_y=64;
    enemy->enemy_animations_effects->effect_attack->alignment_x=0;
          enemy->enemy_animations_effects->effect_attack->alignment_y=0;
    if (enemy_type == 1)
    {
        enemy->enemy_animations->breathe = game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_breathe_animation;
        enemy->enemy_animations->breathe.currentFrame = rand_num_within(0,3);
        enemy->enemy_animations->walk = game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_walk_animation;
        enemy->enemy_animations->attack = game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_attack_animation;
        enemy->enemy_animations->fall = game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_fall_animation;
        enemy->enemy_animations->corpse=game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_corpse_animation;
        enemy->enemy_animations->receiving_damage=game_anim->animations->enemies_animation->skeleton_enemies_animations->skeleton_receiving_damage_animation;
        //enemy->current_animation = &enemy->enemy_animations->walk;
        enemy->current_animation[0] = &enemy->enemy_animations->breathe;
        enemy->enemy_animations->size_x = rand_num_within(114,132);
        enemy->enemy_animations->size_y = rand_num_within(114,132);
         enemy->enemy_animations->alignment_x =64;
          enemy->enemy_animations->alignment_y =96;
          enemy->enemy_animations_effects->effect_attack->alignment_x=-38;
          enemy->enemy_animations_effects->effect_attack->alignment_y=-56;
    }
    else if (enemy_type == 0)
    {
        
        if (skin == CHICKEN_ZOMBIE)
        {
            enemy->enemy_animations->breathe = game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_breathe_animation;
            enemy->enemy_animations->breathe.currentFrame = rand_num_within(0,3);
            enemy->enemy_animations->walk = game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_walk_animation;
            enemy->enemy_animations->attack = game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_attack_animation;
            enemy->enemy_animations->fall =game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_fall_animation;
            enemy->enemy_animations->corpse = game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_corpse_animation;
            enemy->enemy_animations->receiving_damage =game_anim->animations->enemies_animation->arm_enemies_animations->arm_0_receiving_damage_animation;
            enemy->current_animation[0] = &enemy->enemy_animations->breathe;
            enemy->enemy_animations->size_x = rand_num_within(48,64);
            enemy->enemy_animations->size_y = rand_num_within(48,64);
            enemy->enemy_animations->alignment_x =32;
          enemy->enemy_animations->alignment_y =32;
          enemy->enemy_animations->skin = CHICKEN_ZOMBIE;
          enemy->enemy_characteristics->enemy_stamina->max_stamina = rand_num_within(4,8);
          enemy->enemy_characteristics->enemy_stamina->stamina=rand_num_within(0,8);
          enemy->enemy_characteristics->enemy_stamina->stamina_regeneration = rand_num_within(0,2);
        }
        else if( skin ==ARM_ZOMBIE)
        {
            enemy->enemy_animations->breathe = game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_breathe_animation;
            enemy->enemy_animations->breathe.currentFrame = rand_num_within(0,3);
            enemy->enemy_animations->walk = game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_walk_animation;
            enemy->enemy_animations->attack = game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_attack_animation;
            enemy->enemy_animations->fall =game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_fall_animation;
            enemy->enemy_animations->corpse = game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_corpse_animation;
            enemy->enemy_animations->receiving_damage =game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_receiving_damage_animation;
            enemy->enemy_animations->preparation =game_anim->animations->enemies_animation->arm_enemies_animations->arm_1_preparation_animation;

            enemy->current_animation[0] = &enemy->enemy_animations->breathe;
            enemy->enemy_animations->size_x = rand_num_within(48,64);
            enemy->enemy_animations->size_y = rand_num_within(48,64);
            enemy->enemy_animations->alignment_x =32;
          enemy->enemy_animations->alignment_y =32;
          enemy->enemy_animations->skin = ARM_ZOMBIE;
          enemy->enemy_characteristics->enemy_stamina->max_stamina = rand_num_within(60,80);
          enemy->enemy_characteristics->enemy_stamina->stamina=rand_num_within(60,80);
          enemy->enemy_characteristics->enemy_stamina->stamina_regeneration = rand_num_within(0,2);
          enemy->enemy_characteristics->fast_max_physical_damage = 10;
          enemy->enemy_characteristics->fast_min_physical_damage =30;
        }
    }
    else if (enemy_type == 2)
    {
        enemy->enemy_animations->breathe = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_breathe_animation;
        enemy->enemy_animations->breathe.currentFrame = rand_num_within(0,3);
        enemy->enemy_animations->walk = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_walk_animation;
        enemy->enemy_animations->attack = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_attack_animation;
        enemy->enemy_animations->fall = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_fall_animation;
        enemy->enemy_animations->corpse = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_corpse_animation;
        enemy->enemy_animations->receiving_damage = game_anim->animations->enemies_animation->zombie_enemies_animations->zombie_receiving_damage_animation;
        //enemy->current_animation = &enemy->enemy_animations->walk;
        enemy->current_animation[0] = &enemy->enemy_animations->breathe;
        enemy->enemy_animations->size_x = rand_num_within(84,92);
        enemy->enemy_animations->size_y = rand_num_within(84,92);
         enemy->enemy_animations->alignment_x =48;
          enemy->enemy_animations->alignment_y =64;
        if (skin == RESETTER_ZOMBIE)
        {

            enemy->enemy_main->enemy_stats->max_timer = 4;
            enemy->enemy_main->enemy_stats->current_timer = 0;
            enemy->enemy_animations->skin =  RESETTER_ZOMBIE;
        }
        else
        {
            enemy->enemy_animations->skin =  0;
        }
        
        
    }
    else if (enemy_type == 3)
    {
        enemy->enemy_animations->breathe = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_breathe_animation;
        enemy->enemy_animations->breathe.currentFrame = rand_num_within(0,3);
        enemy->enemy_animations->walk = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_walk_animation;
        enemy->enemy_animations->attack = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_attack_animation;
        enemy->enemy_animations->fall = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_fall_animation;
        enemy->enemy_animations->corpse = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_corpse_animation;
        enemy->enemy_animations->receiving_damage = game_anim->animations->enemies_animation->knight_zombie_enemies_animations->knight_zombie_receiving_damage_animation;

        //enemy->current_animation = &enemy->enemy_animations->walk;
        enemy->current_animation[0] = &enemy->enemy_animations->breathe;
        enemy->enemy_animations->size_x = rand_num_within(114,132);
        enemy->enemy_animations->size_y = rand_num_within(114,132);
         enemy->enemy_animations->alignment_x =64;
          enemy->enemy_animations->alignment_y =96;
    }
    
    else
    {
        enemy->current_animation = NULL;
    }
    //enemy_indexes +=1;
    enemy->enemy_main->name = textur(ENEMY_TEXTUR,enemy_type);
    Vector2 s_p =  {start_posX,start_posY};
    Vector2 start_pixels_pos =  {start_posX*64+32,start_posY*64+32};
    enemy->enemy_position->position_tiles->pos_tiles =s_p;
    enemy->enemy_position->position_pixels->pos_pixels =start_pixels_pos;
    //enemy->path_to_player = alloc_alloc(alloc,sizeof(Vector2*));
     enemy->enemy_characteristics->heal_points =enemy_heal_points[enemy_type];
    enemy->enemy_characteristics->min_physical_damage = enemy_damage[enemy_type][0]; 
    enemy->enemy_characteristics->max_physical_damage = enemy_damage[enemy_type][1];
    enemy->enemy_characteristics->defense = enemy_defens[enemy_type];

    return enemy;
}

void append_enemy_to_queue(MAIN* main,Enemy *enemy, int map_index)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    EnemyMap *enemy_map = game_data->maps->enemy_map;
    LlistManager*current_map;
    if (map_index == ENEMY_MAP)
    {
        current_map = enemy_map->enemy_map;
        llist_append(current_map,enemy);
        //append_to_anim_enemy_list_updater(game_data,game_anim,enemy);

    }
    else if (map_index == ENEMY_QUEUE)
    {
        current_map = enemy_map->move_queue;
        llist_append(current_map,enemy);
        append_to_anim_enemy_list_updater(main,enemy);
    }
}

bool enemy_map_match_id(void* enemy_,void*index_)
{
    Enemy* enemy = (Enemy*)enemy_;
    int index = (int)(intptr_t)index_;
    if(enemy->enemy_main->index==index)
    {return true;
    }
    else
    {
        return false;
    }
}
void enemy_deleter(void* enemy_)
{
    Enemy* enemy = (Enemy*)enemy_;
    Allocator* alloc = enemy->alloc;
    destroy_allocator(alloc);
}
void delete_from_enemy_map(MAIN* main,int id,ENEMY_QUEUE_ pool_id)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    EnemyMap *enemy_map=game_data->maps->enemy_map;
    LlistManager* manager;
    if(pool_id==ENEMY_MAP)
    {
        manager = enemy_map->enemy_map;
        llist_find_and_delete(manager,enemy_map_match_id,
        enemy_deleter,(void*)(intptr_t)(id));
    }
    else
    {
        manager = enemy_map->move_queue;
        llist_find_and_delete(manager,enemy_map_match_id,
        NULL,(void*)(intptr_t)(id));
    }
    
}
