#include "void_anim_work.h"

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
        vanim_update_animation_ptr((Animation*)main_anim->anim)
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
void vanim_deleter_main_anim(MainAnim* main_anim)
{
    free(main_anim);
}
