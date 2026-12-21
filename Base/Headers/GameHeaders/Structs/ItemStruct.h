#ifndef ITEM_STRUCT_H
#define ITEM_STRUCT_H
#include "raylib.h"
#include "AllocatorType.h"
#include "AnimationStruct.h"
typedef struct ItemTilesPos
{
    Vector2 pos_tiles;

}ItemTilesPos;
typedef struct ItemPixelsPos
{
    Vector2 pos_pixels;

}ItemPixelsPos;
typedef struct ItemPos
{
    ItemTilesPos* position_tiles;
    ItemPixelsPos* position_pixels;


}ItemPos;
typedef struct ItemMain
{
    char* name;
    int index;
    int value;
    int textur_index;
    int pos_index;
    Animation anim;
}ItemMain;
typedef struct Item
{
    ItemMain* item_main;
    ItemPos* item_position;
    Animation* cur_anim;
    Allocator* alloc;
}Item;
#endif