#ifndef STRUCTURS_INIT_API_H
#define STRUCTURS_INIT_API_H


#include "raylib.h"
#include "GameTypes.h"
typedef struct AnimationMainMap AnimationMainMap;

Player *create_player(Allocator *alloc, int start_posX, int start_posY);

ActionsMap *create_action_map(Allocator *alloc, int tilesX, int tilesY);

Action *create_action(int flow, int object_type, int object_index, int *movement_type, int *action_type, int during_type, int affected_type, int affected_index, Vector2 *position_pixels, Vector2 old_tile, Vector2 new_tile, float max_fill, float amount_full_anim, float speed);


GAME_DATA *create_game_data();

AnimationMainMap *create_animation_main_map(GAME_ANIM *game_anim);

GAME_ANIM *create_game_anim();

ItemsMap *create_items_map(Allocator *alloc, int tilesX, int tilesY);

Cell *create_cell(Allocator *alloc);

FogMap *create_fog_map(Allocator *alloc, int tilesX, int tilesY);

CellsMap *create_cells_map(Allocator *alloc, int tilesX, int tilesY, int tileSize);

CollisionMap *create_collision_map(Allocator *alloc, int tilesX, int tilesY);

EnemyMap *create_enemy_map(Allocator *alloc, int enemy_indexes, int tilesX, int tilesY);

void raw_initialization_cells(Allocator *alloc, CellsMap *cells_map);

Path *create_path_structur(Allocator *alloc, int tilesX, int tilesY);

GAME_MAIN *create_game_main();

#endif
