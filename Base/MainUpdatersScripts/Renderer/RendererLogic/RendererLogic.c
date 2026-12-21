#include "RendererLogicAPI.h"
#include "RendererMapAPI.h"
#include "RendererActionsTilesAPI.h"
#include "RendererEntitiesAPI.h"

void GAME_DRAW(GAME_DATA *game_data,GAME_ANIM* game_anim)
{
    game_draw(game_data,game_anim);
}
void game_draw(GAME_DATA *game_data,GAME_ANIM* game_anim)
{
    map_draw(game_data,game_anim);
    actions_glow_tiles_draw(game_data,game_anim);
    player_draw(game_data);
    draw_enemy(game_data,game_anim);
    fog_draw(game_data,game_anim);
}
