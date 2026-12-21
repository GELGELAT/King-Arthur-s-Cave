#ifndef GAME_MAPS_STRUCT_H
#define GAME_MAPS_STRUCT_H

#include "raylib.h"
#include "LlistType.h"
#include "AllocatorType.h"
typedef struct Enemy Enemy;
typedef struct Action Action;

typedef struct ActionsMap
{
    LlistManager* actions_main_queue;
    LlistManager*actions_effects_queue;
    char** tiles_glow;
    int current_state;
    Allocator* alloc;
}ActionsMap;
typedef struct EnemyMap
{
    LlistManager * move_queue;
    LlistManager * enemy_map;
    int** index_map;
    Allocator* alloc;
}EnemyMap;


typedef struct ItemsMap
{
    int** index_map;
    LlistManager* items_map;
    Allocator* alloc;
}ItemsMap;
typedef struct FogMap
{
    char** grid;
    int tilesX;
    int tilesY;
    Allocator* alloc;
}FogMap;
typedef struct CollisionMap
{
    char** grid;
    int tilesX;
    int tilesY;
    Allocator* alloc;
}CollisionMap;
typedef struct Cell
{
    char** objects;
    Vector2 positin;
    int amount_objects;
}Cell;
typedef struct CellsMap
{
    Cell*** cells;
    int tilesX;
    int tilesY;
    int tileSize;
    Allocator* alloc;
}CellsMap;
typedef struct Maps
{
    CellsMap* cells_map;
    CollisionMap* collision_map;
    FogMap* fog_map;
    ItemsMap* items_map;
    EnemyMap* enemy_map;
    ActionsMap* actins_map;
}Maps;

#endif