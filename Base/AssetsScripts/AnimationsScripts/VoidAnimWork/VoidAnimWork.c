#include "VoidAnimWorkAPI.h"
#include <stdlib.h>
#include "AnimationStruct.h"
#include "AnimationsUpdaterAPI.h"
#include "LlistAPI.h"
#include <stddef.h>
#include "LlistType.h"
#include "GameMainStruct.h"


MainAnim* vanim_create(void* anim, AnimType type)
{
    MainAnim* manim = malloc(sizeof(MainAnim));
    if (!manim) return NULL;
    manim->anim=anim;
    manim->type=type;
    return manim;
}
void vanim_manager_updater(void* main_anim_,void* null_1,void* null_2)
{
    MainAnim*main_anim=(MainAnim*)main_anim_;
    AnimType type = main_anim->type;
    if(type == ANIM_PTR)
    {
        vanim_update_animation_ptr((Animation*)main_anim->anim);
    }
    else
    {
        vanim_update_animation_2_ptr((Animation**)main_anim->anim);
    }
}
void vanim_update_animation_ptr(Animation* anim )
{
    update_animation(anim);
}
void vanim_update_animation_2_ptr(Animation** anim)
{
    update_animation(anim[0]);
}

void vanim_append_anim_2_ptr_to_llist(MAIN* main,Animation** anim)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* manager = game_anim->maps->animation_main_map->anim_main_map;
    MainAnim*main_anim = vanim_create(anim,ANIM_2_PTR);
    llist_append(manager,main_anim);
}
void vanim_append_anim_ptr_to_llist(MAIN* main,Animation* anim)
{
    
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* manager = game_anim->maps->animation_main_map->anim_main_map;
    MainAnim*main_anim = vanim_create(anim,ANIM_PTR);
    llist_append(manager,main_anim);
}
void vanim_delete_anim_ptr_from_llist(MAIN* main,Animation* anim)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* manager = game_anim->maps->animation_main_map->anim_main_map;
    llist_find_and_delete(manager,vanim_match_anim_ptr,vanim_deleter_main_anim,anim);
}
bool vanim_match_anim_ptr(void* main_anim_,void* anim_)
{
    MainAnim*main_anim=(MainAnim*)main_anim_;
    Animation*anim=(Animation*)anim_;
    if(main_anim->type==ANIM_PTR&&main_anim->anim==anim)
    return true;
    return false;
}
void vanim_delete_anim_2_ptr_from_llist(MAIN* main,Animation** anim)
{
    GAME_DATA*game_data=main->game_main->game_data;
    GAME_ANIM*game_anim=main->game_main->game_anim;
    GUI_DATA*gui_data=main->gui_main->gui_data;
    GUI_ANIM*gui_anim=main->gui_main->gui_anim;
    LlistManager* manager = game_anim->maps->animation_main_map->anim_main_map;
    llist_find_and_delete(manager,vanim_match_anim_2_ptr,vanim_deleter_main_anim,anim);
}
bool vanim_match_anim_2_ptr(void* main_anim_,void* anim_)
{
    MainAnim*main_anim=(MainAnim*)main_anim_;
    Animation*anim=(Animation*)anim_;
    if(main_anim->type==ANIM_2_PTR&&main_anim->anim==anim)
    return true;
    return false;
}
void vanim_deleter_main_anim(void* main_anim_)
{
    MainAnim*main_anim=(MainAnim*)main_anim_;
    free(main_anim);
}
