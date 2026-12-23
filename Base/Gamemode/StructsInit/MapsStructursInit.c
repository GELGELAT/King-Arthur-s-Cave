#include "MapsStructursInitAPI.h"
#include "AllocatorAPI.h"
#include "LlistAPI.h"
#include "GameMapsStruct.h"


ItemsMap* create_items_map(int tilesX, int tilesY)
{
    Allocator* alloc = create_alloc(sizeof(ItemsMap)+sizeof(int*)*tilesX+sizeof(int)*tilesY*tilesX);
    ItemsMap* map = alloc_alloc(alloc,sizeof(ItemsMap));
    map->alloc=alloc;
    map->index_map = alloc_alloc(alloc,sizeof(int*)*tilesX);
    map->items_map = llist_manager_create();
    for (int x =0;x<tilesX;x++)
    {
        map->index_map[x] = alloc_alloc(alloc,sizeof(int)*tilesY);
        for (int y = 0; y<tilesY;y++)
        {
            map->index_map[x][y] = -1;
        }
    }
    return map;
}
Cell* create_cell(Allocator* alloc)
{
    Cell* cell = alloc_alloc(alloc, sizeof(Cell));
    cell->objects = (char**)alloc_alloc(alloc, sizeof(char*)*4);
    return cell;
}

FogMap* create_fog_map(int tilesX, int tilesY)
{
    Allocator* alloc = create_alloc(sizeof(FogMap)+sizeof(char*)*tilesX+sizeof(char)*tilesY*tilesX);
    FogMap* map = alloc_alloc(alloc,sizeof(FogMap));
    map->alloc=alloc;
    map->grid = (alloc_alloc(alloc,sizeof(char*)*tilesX));
    for (int x =0;x<tilesX;x++)
    {
        map->grid[x] = (char*)(alloc_alloc(alloc,sizeof(char)*tilesY));
        for (int y = 0; y<tilesY;y++)
        {
            map->grid[x][y] = 'f';
        }
    }
    return map;
}

CellsMap* create_cells_map(int tilesX, int tilesY, int tileSize)
{
    Allocator* alloc = create_alloc(sizeof(CellsMap)+tilesX*sizeof(Cell**)+tilesX*tilesY*sizeof(Cell*)+tilesX*tilesY*sizeof(Cell)+tilesX*tilesY*sizeof(char*)*4);
    CellsMap* object = alloc_alloc(alloc,sizeof(CellsMap));
    object->alloc=alloc;
    object->tilesX = tilesX;
    object->tilesY = tilesY;
    object->tileSize = tileSize;
    object->cells = (alloc_alloc(alloc,tilesX*sizeof(Cell**)));
    for (int x = 0;x<tilesX;x++)
    {
        object->cells[x] = alloc_alloc(alloc,tilesY*sizeof(Cell*));
        
        for (int y = 0; y< tilesY;y++)
        {
            object->cells[x][y] = create_cell(alloc);
            object->cells[x][y]->objects[1]=NULL; ///ПОБЕДАААААААААААААААААА
            object->cells[x][y]->positin = (Vector2){x*tileSize,y*tileSize};

        }
    }
    return object;
}

CollisionMap* create_collision_map(int tilesX, int tilesY)
{
    Allocator* alloc =create_alloc(sizeof(CollisionMap)+sizeof(char*)*tilesX+sizeof(char)*tilesY*tilesX);
    CollisionMap* collision_map = alloc_alloc(alloc,sizeof(CollisionMap));
    collision_map->alloc =alloc;
    collision_map->tilesX = tilesX;
    collision_map->tilesY = tilesY;
    collision_map->grid = (char**)(alloc_alloc(alloc,sizeof(char*)*tilesX));
    for (int x =0;x<tilesX;x++)
    {
        collision_map->grid[x] = (char*)(alloc_alloc(alloc,sizeof(char)*tilesY));
        for (int y = 0; y<tilesY;y++)
        {
            collision_map->grid[x][y] = 'f';
        }
    }
    return collision_map;
}

void raw_initialization_cells(CellsMap* cells_map)
{
    int tile_size = cells_map->tileSize;
    int tilesX = cells_map->tilesX;
    int tilesY = cells_map->tilesY;
    int amount = 1;
    for (int x = 0; x<tilesX;x++)
    {
        for (int y = 0; y<tilesY;y++)
        {
            Vector2 positin = {x*tile_size,y*tile_size};
            cells_map->cells[x][y]->positin = positin;
            


            cells_map->cells[x][y]->amount_objects = amount;
        }
    }

}
