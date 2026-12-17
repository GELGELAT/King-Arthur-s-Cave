#ifndef VOID_ANIM_WORK_H
#define VOID_ANIM_WORK_H
#include "structurs.h"
#include <stdlib.h>
#include <stdbool.h>
#include "AnimationsUpdater.h"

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

void vanim_append_anim_2_ptr_to_llist(GAME_ANIM *game_anim, Animation **anim);

void vanim_append_anim_ptr_to_llist(GAME_ANIM *game_anim, Animation *anim);

void vanim_delete_anim_ptr_from_llist(GAME_ANIM *game_anim, Animation *anim);

bool vanim_match_anim_ptr(void *main_anim_, void *anim_);

void vanim_delete_anim_2_ptr_from_llist(GAME_ANIM *game_anim, Animation **anim);

bool vanim_match_anim_2_ptr(void *main_anim_, void *anim_);
#endif
