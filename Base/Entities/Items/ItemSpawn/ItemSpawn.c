#include "ItemSpawnAPI.h"
#include "ItemLogicVars.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include <stddef.h>
#include "ItemStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include "AnimationsLogicAPI.h"
#include "AllocatorAPI.h"
#include "ItemMiscAPI.h"
#include "MiscScriptsAPI.h"
#include <stdlib.h>
#include <LlistAPI.h>

Item* spawn_item(MAIN* main,int pos_x,int pos_y,char* item_type)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    Item* item = create_item(main,items_indices,pos_x,pos_y,item_type);
    
    
    append_to_items_map(main,item);
    CellsMap* objects_map = game_data->maps->cells_map;
    if (objects_map->cells[pos_x][pos_y]->objects[1] == NULL)
    {
        objects_map->cells[pos_x][pos_y]->objects[1] = item_type;
    }
    append_item_anim_to_arr(main,item->cur_anim);
    return item;
}
Item* create_item(MAIN* main,int index,int pos_x,int pos_y,char* item_type)
{
    Allocator* alloc = create_alloc(sizeof(Item)+sizeof(ItemMain)
    +sizeof(ItemPos)+sizeof(ItemPixelsPos)+sizeof(ItemTilesPos)+sizeof(Animation)+sizeof(Animation*));
    Item* item = alloc_alloc(alloc,sizeof(Item));
    ItemMain* item_main = alloc_alloc(alloc,sizeof(ItemMain));
    ItemPos* item_position = alloc_alloc(alloc,sizeof(ItemPos));
    ItemPixelsPos* position_pixels = alloc_alloc(alloc,sizeof(ItemPixelsPos));
    ItemTilesPos* position_tiles = alloc_alloc(alloc,sizeof(ItemTilesPos));
    
    item->item_main =item_main;
    item->item_position = item_position;
    item->item_position->position_pixels =position_pixels;
    item->item_position->position_tiles = position_tiles;
    item->item_main->name = item_type;
    item->item_main->index = index; 
    
    items_indices+=1;
    item->item_position->position_tiles->pos_tiles = (Vector2){pos_x,pos_y};
    item->item_main->value = determine_value(item_type);
    item->item_main->textur_index = rand_num_within(0,3);
    item->item_main->pos_index = rand_num_within(0,3);
    item->alloc=alloc;
    int* item_info = get_item_type_textur_type(item_type);
    if (item_info !=NULL)
    {
        item->item_main->anim = create_item_animation(main,item_info[0],item_info[1],item->item_main->index);
        free(item_info);
    }
    item->cur_anim=&item->item_main->anim;
    return item;
}


void append_to_items_map(MAIN* main,Item* item)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    int pos_x = item->item_position->position_tiles->pos_tiles.x;
    int pos_y = item->item_position->position_tiles->pos_tiles.y;
    int index = item->item_main->index;
    ItemsMap* map = game_data->maps->items_map;
    map->index_map[pos_x][pos_y] = index;
    llist_append(map->items_map,item);
}
void delete_from_items_map(MAIN* main,Item* item)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager * map = game_data->maps->items_map->items_map;
    llist_find_and_delete(map,item_match,item_deleter,item);
}
bool item_match(void* item1_,void * item2_)
{
    Item* item1 = (Item*) item1_;
    Item* item2 = (Item*) item2_;
    if(item1==item2)
    return 1;
    return 0;
}
void item_deleter(void* item_)
{
    Item* item = (Item*) item_;
    destroy_allocator(item->alloc);
}
Item* item_get_by_index(MAIN* main,int index)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager * map = game_data->maps->items_map->items_map;
    return llist_find(map,item_match_by_index,(void*)(intptr_t)index);
}
bool item_match_by_index(void* item1_,void * index_)
{
    Item* item1 = (Item*) item1_;
    int index = (int)(intptr_t) index_;
    if(item1->item_main->index==index)
    return 1;
    return 0;
}
Animation create_item_animation(MAIN* main,int object_type,int textur_type,int object_id)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    Animation anim;
    if (object_type ==EXP_ASSET)
    {   
        if (textur_type == SMALL_TYPE)
        {
            anim = game_anim->animations->items_animation->misc_animation->exps_animation->small_exp;
            anim.currentFrame = rand_num_within(0,3);
            anim.index = object_id;
            anim.isPlaying = true;
        }
        else if (textur_type == MEDIUM_TYPE)
        {
            anim = game_anim->animations->items_animation->misc_animation->exps_animation->medium_exp;
        }
        anim.currentFrame = rand_num_within(0,3);
        anim.index = object_id;
        anim.isPlaying = true;
    }
    else if (object_type ==HEALS_ASSET)
    {   
        if (textur_type == SMALL_TYPE)
        {
            anim = game_anim->animations->items_animation->misc_animation->heals_animation->small_heals;
            
        }
        else if (textur_type == MEDIUM_TYPE)
        {
            anim = game_anim->animations->items_animation->misc_animation->heals_animation->medium_heals;
        }
        anim.currentFrame = 0;
        anim.index = object_id;
        anim.isPlaying = true;
    }
    else if (object_type ==ARMOR_CHEST_ASSET) 
    {   
        if (textur_type == 0)
        {
            anim = game_anim->animations->items_animation->equipment_animation->armors_animation->wooden_armor;
        }
        else if (textur_type == 1)
        {
            anim = game_anim->animations->items_animation->equipment_animation->armors_animation->leather_armor;
        }
        else if (textur_type == 2)
        {
            anim = game_anim->animations->items_animation->equipment_animation->armors_animation->iron_armor;
        }
        else if (textur_type == 3)
        {
            anim = game_anim->animations->items_animation->equipment_animation->armors_animation->mithril_armor;
        }
        anim.currentFrame = 0;
        anim.index = object_id;
        anim.isPlaying = true;
    }
    else if (object_type ==WEAPON_ASSET) 
    {   
        if (textur_type == 0)
        {
            anim = game_anim->animations->items_animation->equipment_animation->swords_animation->wooden_weapon;
        }
        else if (textur_type == 1)
        {
            anim = game_anim->animations->items_animation->equipment_animation->swords_animation->stone_weapon;
        }
        else if (textur_type == 2)
        {
            anim = game_anim->animations->items_animation->equipment_animation->swords_animation->iron_weapon;
        }
        else if (textur_type == 3)
        {
            anim = game_anim->animations->items_animation->equipment_animation->swords_animation->mithril_weapon;
        }
        anim.currentFrame = 0;
        anim.index = object_id;
        anim.isPlaying = true;
    }
    else if (object_type ==HELMET_ASSET) 
    {   
        if (textur_type == 0)
        {
            anim = game_anim->animations->items_animation->equipment_animation->helmets_animation->wooden_HELMET;
        }
        else if (textur_type == 1)
        {
            anim = game_anim->animations->items_animation->equipment_animation->helmets_animation->leather_HELMET;
        }
        else if (textur_type == 2)
        {
            anim = game_anim->animations->items_animation->equipment_animation->helmets_animation->iron_HELMET;
        }
        else if (textur_type == 3)
        {
            anim = game_anim->animations->items_animation->equipment_animation->helmets_animation->mithril_HELMET;
        }
        anim.currentFrame = 0;
        anim.index = object_id;
        anim.isPlaying = true;
    }
    return anim;
}