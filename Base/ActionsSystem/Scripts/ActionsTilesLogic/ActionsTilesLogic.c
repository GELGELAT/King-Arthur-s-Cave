#include "ActionsTilesLogicAPI.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "MiscScriptsAPI.h"
#include "AnimationStruct.h"
#include "VoidAnimWorkAPI.h"
 

Vector2 actions_tiles_glow_plus_one[4] = {{0,-1},{1,0},{0,1},{-1,0}};
int actions_tiles_glow_plus_one_amount = 4;




void actions_mark_tiles(MAIN* main,Vector2 current_pos,Vector2* mark_increments,int amount_increments)
{
        GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    char** tiles_map = game_data->maps->actins_map->tiles_glow;
    for (int i=0;i<amount_increments;i++)
    {
        Vector2 current_mark_tile = vector_sum(current_pos,mark_increments[i]);
        
        int current_mark_tile_x = current_mark_tile.x;
        int current_mark_tile_y = current_mark_tile.y;
        int rand_textur = rand_num_within(1,4);
        tiles_map[current_mark_tile_x][current_mark_tile_y] = '0' + rand_textur;
    }

}

void actions_clear_mark_tiles(MAIN* main)
{
        GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    char** tiles_map = game_data->maps->actins_map->tiles_glow;

    for (int i =0;i<game_data->maps->cells_map->tilesX;i++)
    {
        for (int j =0;j<game_data->maps->cells_map->tilesY;j++)
        {
            tiles_map[i][j] = '0';
        }
    }
}
bool actions_mouse_click_check(MAIN* main,Vector2 mouse_click)
{
        GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    int mouse_click_x = mouse_click.x;
    int mouse_click_y = mouse_click.y;
    char** tiles_map = game_data->maps->actins_map->tiles_glow;
    print_char_map(game_data,tiles_map);
    if (tiles_map[mouse_click_x][mouse_click_y]>='1' &&tiles_map[mouse_click_x][mouse_click_y]<='4' )
    {
        return true;
    }
    else
    {
        return false;
    }
}
void init_actions_tiles_queue(MAIN* main)
{
        GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_animation);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_glow_effect_animation_1);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_glow_effect_animation_2);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_glow_effect_animation_3);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_glow_effect_animation_4);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_line_animation_1);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_line_animation_2);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_line_animation_3);
    vanim_append_anim_ptr_to_llist(game_anim,&game_anim->animations->world_animation->tiles_animation->action_tiles_animations->tiles_backlight_line_animation_4);


}