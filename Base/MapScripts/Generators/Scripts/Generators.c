#include "GeneratorsAPI.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "AllocatorAPI.h"
#include "AdjacentWallsMapStruct.h"
#include "CaveGeneratorAPI.h"

void generate_cave_cellular_smoothing(MAIN* main)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    /*
    создаём карту соседних стен
    случайно разбрасываем стены
    смотрим карту соседних стен
    применяем клеточное сглаживание
    */
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    Allocator* alloc_awp = create_alloc(1024*1024);
    adjacent_walls_map* adjacent_walls_map = create_adjacent_walls_map(alloc_awp,tilesX,tilesY);
    random_filling(main);
    for (int i = 0; i<3;i++)
    {
        build_adjacent_walls_map(main,adjacent_walls_map);
        cellular_smoothing(main,adjacent_walls_map);
    }
    destroy_allocator(alloc_awp);
}