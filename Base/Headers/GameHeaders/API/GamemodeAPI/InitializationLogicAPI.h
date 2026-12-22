#ifndef INITIALIZATION_API_H
#define INITIALIZATION_API_H



#include "GameMainTypes.h"
#include "GUIMainType.h"






void WINDOW_INIT(MAIN* main);

void GAME_INIT(MAIN* main, int tilesX, int tilesY, int tileSize);

void game_data_init(MAIN* main, int tilesX, int tilesY, int tileSize);

void window_init(MAIN* main);

void structurs_initialization(MAIN* main, int tilesX, int tilesY, int tileSize);

void anim_init(MAIN* main);

void path_init(MAIN* main);

void items_map_init(MAIN* main);

void allcator_init(MAIN* main);

void player_init(MAIN* main);

void cells_map_init(MAIN* main, int tilesX, int tilesY, int tileSize);

void camera_init(MAIN* main);

void spawn_pos_init(MAIN* main);


void collision_map_init(MAIN* main);

void action_map_init(MAIN* main);

void fog_init(MAIN* main);

void cave_init(MAIN* main);

void map_objects_init(MAIN* main);

void enemy_map_init(MAIN* main);


void enemy_init(MAIN* main);

void items_init(MAIN* main);

#endif
