#ifndef RENDERER_MAP_API_H
#define RENDERER_MAP_API_H

#include "GameMainTypes.h"
#include "raylib.h"



void map_draw(MAIN* main);

void fog_draw(MAIN* main);

void drawing_objects(MAIN* main, char **objects, int tile_x, int tile_y, Vector2 pos_1, Vector2 pos_2);

void draw_floor_wall(MAIN* main, char **objects, Vector2 pos_1, Vector2 pos_2);

void draw_fog(char **objects, Vector2 pos_1, Vector2 pos_2);

void floor_tile_draw(MAIN* main, Vector2 pos, int frame_index);

void wall_tile_draw(MAIN* main, Vector2 pos, int frame_index);


#endif


