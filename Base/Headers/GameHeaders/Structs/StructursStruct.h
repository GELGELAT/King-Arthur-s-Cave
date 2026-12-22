#ifndef STRUCTURS_STRUCT_H
#define STRUCTURS_STRUCT_H
#include "raylib.h"
#include "AnimationStruct.h"

#include "AllocatorType.h"

typedef struct RopePos
{
    Vector2 pos_rel;
    Vector2 pos_pix;
}RopePos;
typedef struct RopeInfo
{
    bool is_take;
}RopeInfo;
typedef struct Rope
{
    RopeInfo* info;
    RopePos* pos;
    Animation* anim_ptr;
    Animation anim;
    Texture2D texture;
    Allocator* alloc;
}Rope;
typedef struct Structurs
{
    Rope* rope;
}Structurs;

#endif