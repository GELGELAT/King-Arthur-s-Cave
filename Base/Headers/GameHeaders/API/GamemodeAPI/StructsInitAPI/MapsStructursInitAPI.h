#ifndef MAPS_STRUCTURS_INIT_H
#define MAPS_STRUCTURS_INIT_H

#include "GameMapsTypes.h"
#include "AllocatorType.h"


ItemsMap* create_items_map(Allocator* alloc,int tilesX, int tilesY);
Cell* create_cell(Allocator* alloc);

FogMap* create_fog_map(Allocator* alloc,int tilesX, int tilesY);

CellsMap* create_cells_map(Allocator* alloc_,int tilesX, int tilesY, int tileSize);

CollisionMap* create_collision_map(Allocator* alloc,int tilesX, int tilesY);

void raw_initialization_cells(Allocator* alloc,CellsMap* cells_map);
#endif
