#include "RendererLogicAPI.h"
#include "RendererMapAPI.h"
#include "RendererActionsTilesAPI.h"
#include "RendererEntitiesAPI.h"
#include "StructursAPI.h"

void GAME_DRAW(MAIN* main)
{
    game_draw(main);
}
void game_draw(MAIN* main)
{
    map_draw(main);
    actions_glow_tiles_draw(main);
    player_draw(main);
    draw_enemy(main);
    structurs_draw(main);
    //fog_draw(main);
}
