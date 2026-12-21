#include "EnemiesStructursInitAPI.h"
#include "EnemyVars.h"
#include "GameMapsStruct.h"
#include "LlistAPI.h"
#include "AllocatorAPI.h"
#include "GameMiscStruct.h"

int enemy_indexes = 0;

EnemyMap* create_enemy_map(int enemy_indexes,int tilesX,int tilesY)
{
    Allocator* alloc = create_alloc(sizeof(EnemyMap)+sizeof(int*)*tilesX+sizeof(int)*tilesY*tilesX);
    EnemyMap* enemy_map = alloc_alloc(alloc,sizeof(EnemyMap));

    enemy_map->enemy_map = llist_manager_create();
    enemy_map->move_queue = llist_manager_create();

    enemy_map->index_map = alloc_alloc(alloc,sizeof(int*)*tilesX);
    for (int x = 0;x<tilesX;x++)
    {
        enemy_map->index_map[x] = alloc_alloc(alloc,sizeof(int)*tilesY);
        for (int y = 0;y<tilesY;y++)
        {
            enemy_map->index_map[x][y] = -1;
        }
    }
    enemy_map->alloc=alloc;
    return enemy_map;

}

Path* create_path_structur(int tilesX,int tilesY)
{
     Allocator* alloc = create_alloc(sizeof(Path)+tilesX*sizeof(Vector2*)+tilesX*sizeof(char*)
     +tilesX*sizeof(Vector2)*tilesY+tilesX*sizeof(char)*tilesY);
    Path* path = alloc_alloc(alloc,sizeof(Path));
    path->alloc=alloc;
    path->parents_position_tiles = alloc_alloc(alloc,tilesX*sizeof(Vector2*));
    path->visited_tiles = alloc_alloc(alloc,tilesX*sizeof(char*));
    for (int x = 0; x<tilesX;x++)
    {
        path->parents_position_tiles[x] = alloc_alloc(alloc,sizeof(Vector2)*tilesY);
        path->visited_tiles[x] = alloc_alloc(alloc,sizeof(char)*tilesY);
        for (int y = 0; y<tilesY;y++)
        {
            Vector2 z = {0,0};
            path->parents_position_tiles[x][y] = z;
            path->visited_tiles[x][y] = '0';
        }
    }
    return path;
}