#ifndef VOID_ANIM_WORK_API_H
#define VOID_ANIM_WORK_API_H
#include <stdbool.h>

#include "MainAnimStruct.h"
#include "AnimationTypes.h"
#include "GameMainTypes.h"

MainAnim *vanim_create(void *anim, AnimType type);

void vanim_manager_updater(void *main_anim_, void *main_, void *ctx_);

void vanim_update_animation_ptr(Animation *anim);

void vanim_update_animation_2_ptr(Animation **anim);


void vanim_append_anim_2_ptr_to_llist(MAIN* main, Animation **anim);

void vanim_append_anim_ptr_to_llist(MAIN* main, Animation *anim);

void vanim_delete_anim_ptr_from_llist(MAIN* main, Animation *anim);

bool vanim_match_anim_ptr(void *main_anim_, void *anim_);

void vanim_delete_anim_2_ptr_from_llist(MAIN* main, Animation **anim);

bool vanim_match_anim_2_ptr(void *main_anim_, void *anim_);
void vanim_deleter_main_anim(void *main_anim_);
#endif
