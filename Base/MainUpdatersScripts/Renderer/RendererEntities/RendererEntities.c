#include "RendererEntitiesAPI.h"
#include "EnemyStruct.h"
#include "GameMapsStruct.h"
#include "GameMainStruct.h"
#include <stdlib.h>
#include "LlistAPI.h"
#include "ItemStruct.h"
#include "AssetsLogicVars.h"
#include "PlayerStruct.h"
#include "PlayerVars.h"
#include "AssetsLogicEnumsTypes.h"
#include "TexturStruct.h"
#include "AnimationsLogicAPI.h"
#include "ItemSpawnAPI.h"
#include "GameVars.h"

void draw_enemy_fn(void*enemy_,void *main_, void *ctx_)
{
        MAIN* main = (MAIN*)main_;

    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    Enemy* cur_enemy = (Enemy*)enemy_;

    if (cur_enemy->current_animation != NULL)
    {
        //cur_enemy->current_animation = &cur_enemy->enemy_animations->breathe;
        //pr_int(cur_enemy->current_animation->framesCounter);
        int pos_x = cur_enemy->enemy_position->position_pixels->pos_pixels.x -cur_enemy->enemy_animations->alignment_x;
        int pos_y =cur_enemy->enemy_position->position_pixels->pos_pixels.y -cur_enemy->enemy_animations->alignment_y;
        //pr_int(cur_enemy->current_animation->texture.id);
        draw_animation(cur_enemy->current_animation[0],(Vector2){pos_x,pos_y},cur_enemy->enemy_animations->size_x,cur_enemy->enemy_animations->size_y,4,0,WHITE);
        draw_animation(cur_enemy->enemy_current_effects->current_attack_animation[0],(Vector2){pos_x-cur_enemy->enemy_animations_effects->effect_attack->alignment_x,pos_y-cur_enemy->enemy_animations_effects->effect_attack->alignment_y},cur_enemy->enemy_animations_effects->effect_attack->size_x,cur_enemy->enemy_animations_effects->effect_attack->size_y,4,0,WHITE);
    }
}
void draw_enemy(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    EnemyMap* enemy_map = game_data->maps->enemy_map;
    LlistManager * move_queue= enemy_map->move_queue;
    llist_activate(move_queue,draw_enemy_fn,game_data,game_anim);
}

void draw_item(MAIN* main,char** objects,int x,int y,Vector2 pos_1,Vector2 pos_2)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    int** item_index_map = game_data->maps->items_map->index_map;
    int index_item = item_index_map[(int)y][(int)x];
    //print_int_map(game_data,item_index_map);
    if(index_item <=-1)
    {
        return;
    }
    Item* item = item_get_by_index(main,index_item);
    Animation* anim = item->cur_anim;
    int textur_id = item->item_main->textur_index;
    int pos_index = item->item_main->pos_index;
    for (int i = 0;i<4;i++)
    {
        if (objects[1]==armor_chest_texturs[i])
        {
            draw_animation(anim,pos_1,64,64,4,0,WHITE);
        }
        else if (objects[1]==weapon_texturs[i])
        {
            draw_animation(anim,pos_1,64,64,4,0,WHITE);
        }
        else if (objects[1]==HELMET_texturs[i])
        {
            draw_animation(anim,pos_1,64,64,4,0,WHITE);
        }
    }
    for (int i = 0;i<3;i++)
    {
        if (objects[1]==coins_texturs[i])
        {
            any_coins_draw(game_anim, pos_1,i,textur_id,pos_index);
        }
        else if (objects[1]==heals_texturs[i])
        {
            draw_animation(anim,pos_1,32,32,pos_index,0,WHITE);
        }
        else if (objects[1]==experience_texturs[i])
        {
            draw_animation(anim,pos_1,32,32,pos_index,0,WHITE);
        }
    }

}

void player_draw(MAIN* main)
{

     
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
            //pr_int(cur_enemy->current_animation->texture.id);
    Player* player = game_data->player;
    int pos_player_x = player->player_pos->position_pixels->pos_pixels.x-player->player_anim->player_action_animation->alignment_x;
    int pos_player_y =player->player_pos->position_pixels->pos_pixels.y-player->player_anim->player_action_animation->alignment_y;
    int pos_head_x = player->player_pos->head_pos->current_pos.x;
    int pos_head_y =player->player_pos->head_pos->current_pos.y;

    draw_animation(player->current_animations->current_anim[0],(Vector2){pos_player_x,pos_player_y},player->player_anim->player_action_animation->size_x,player->player_anim->player_action_animation->size_y,4,0,WHITE);
    draw_animation(player->current_animations->current_equipment_anim->current_armor_anim[0],*equipment_pos_list[ARMOR_CHEST_ASSET],player->player_anim->player_head_animation->size_x,player->player_anim->player_head_animation->size_y,4,0,WHITE);
    draw_animation(player->current_animations->current_head_anim[0],(Vector2){pos_head_x,pos_head_y},player->player_anim->player_head_animation->size_x,player->player_anim->player_head_animation->size_y,4,0,WHITE);
    draw_animation(player->current_animations->current_equipment_anim->current_helmet_anim[0],*equipment_pos_list[HELMET_ASSET],player->player_anim->player_head_animation->size_x,player->player_anim->player_head_animation->size_y,4,0,WHITE);
    draw_animation(player->current_animations->current_equipment_anim->current_sword_anim[0],*equipment_pos_list[WEAPON_ASSET],player->player_anim->player_head_animation->size_x,player->player_anim->player_head_animation->size_y,4,sword_rotate[current_direction],WHITE);
    //DrawCircle(game_data->player->player_pos->position_pixels->pos_pixels.x,game_data->player->player_pos->position_pixels->pos_pixels.y, 32.0f, GOLD); 

}
int rand_pos[4][2] = {{0,0},{0,32},{32,0},{32,32}};
void any_coins_draw(MAIN* main, Vector2 pos,int coins_type, int frame_index,int pos_index)
{

    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    
    Texture2D coins_list = game_anim->texturs->items_texturs->misc_texturs->coins_texturs->coins;
    if (coins_type == SMALL_TYPE)
    {
        Rectangle source = game_anim->texturs->items_texturs->misc_texturs->coins_texturs->small_frames[frame_index];
        Rectangle dest = {pos.x+rand_pos[pos_index][0],pos.y+rand_pos[pos_index][1],48,48};
        DrawTexturePro(coins_list,source,dest,(Vector2){0,0}, 0, WHITE);
    }
    else if (coins_type == MEDIUM_TYPE)
    {
        Rectangle source = game_anim->texturs->items_texturs->misc_texturs->coins_texturs->medium_frames[frame_index];
        Rectangle dest = {pos.x+rand_pos[pos_index][0],pos.y+rand_pos[pos_index][1],48,48};
        DrawTexturePro(coins_list,source,dest,(Vector2){0,0}, 0, WHITE);
    }
    
}