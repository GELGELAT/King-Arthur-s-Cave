#ifndef MAIN_ANIM_STRUCT_H
#define MAIN_ANIM_STRUCT_H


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

#endif
