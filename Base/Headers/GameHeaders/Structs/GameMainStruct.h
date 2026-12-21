#ifndef GAME_MAIN_STRUCT_H
#define GAME_MAIN_STRUCT_H

#include "GameTypes.h"
#include "AnotherAnimationTypes.h"
#include "GUIMainType.h"
#include <stdbool.h>

typedef struct GAME_DATA
{
    Player *player;
    Maps *maps;
    Allocators *allocators;
    Misc *misc;
    bool is_game_init;
    Allocator* alloc;
} GAME_DATA;

typedef struct GAME_ANIM
{
    Animations *animations;
    Texturs *texturs;
    Allocator *anim_alloc;
    AnimationMaps *maps;
    Allocator *alloc_struct;
    Allocator* alloc;
} GAME_ANIM;
typedef struct GAME_MAIN
{
    GAME_DATA* game_data;
    GAME_ANIM* game_anim;
    Allocator *alloc;
} GAME_MAIN;

typedef struct MAIN
{
    GUI_MAIN* gui_main;
    GAME_MAIN* game_main;
    bool is_game_init;
    bool is_game_create;
}MAIN;
#endif