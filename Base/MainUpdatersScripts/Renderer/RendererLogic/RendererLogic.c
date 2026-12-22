#include "RendererLogicAPI.h"
#include "RendererMapAPI.h"
#include "RendererActionsTilesAPI.h"
#include "RendererEntitiesAPI.h"

void GAME_DRAW(MAIN* main,MAIN* main)
{
    game_draw(game_data,game_anim);
}
void game_draw(MAIN* main,MAIN* main)
{
    map_draw(game_data,game_anim);
    actions_glow_tiles_draw(game_data,game_anim);
    player_draw(game_data);
    draw_enemy(game_data,game_anim);
    fog_draw(game_data,game_anim);
}
