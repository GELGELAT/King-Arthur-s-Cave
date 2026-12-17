#ifndef VOID_ANIM_WORK_H
#define VOID_ANIM_WORK_H
#include "structurs.h"
#include <stdlib.h>
#include <stdbool.h>

typedef enum AnimType
{
    ANIM_PTR,
    ANIM_2_PTR
}AnimType;

typedef struct MainAnim
{
    AnimType type;
    void* anim;
}MainAnim;

MainAnim *vanim_create(void *anim, AnimType type);

void vanim_manager_updater(void *main_anim_, void *game_data_, void *game_anim_);

void vanim_update_animation_ptr(Animation *anim);

void vanim_update_animation_2_ptr(Animation **anim);

void vanim_deleter_main_anim(MainAnim *main_anim);



#endif

