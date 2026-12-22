#ifndef CAVE_GENERATOR_API_H
#define CAVE_GENERATOR_API_H

#include "AdjacentWallsMapStruct.h"
#include "AllocatorType.h"
#include "GameMainTypes.h"

adjacent_walls_map *create_adjacent_walls_map(Allocator *alloc, int tilesX, int tilesY);

void build_adjacent_walls_map(MAIN* main, adjacent_walls_map *adjacent_walls_map);

void print_adjacent_walls_map(MAIN* main, adjacent_walls_map *adjacent_walls_map);

void random_filling(MAIN* main);

void cellular_smoothing(MAIN* main, adjacent_walls_map *adjacent_walls_map);


#endif
