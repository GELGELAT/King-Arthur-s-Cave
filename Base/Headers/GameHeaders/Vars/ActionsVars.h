#ifndef ACTIONS_VARS_H
#define ACTIONS_VARS_H
extern int action_fall_die[2];
extern int action_corpse_die[2];
extern int action_die_die[2];
extern int action_moving_none[2];
extern int action_mine_none[2];
extern int action_attack_none[2];
extern int action_attack_punch[2];


//ТИПЫ ДЕЙСТВИЙ
extern int movement_without_moving_none[2];
extern int movement_forward_none[2];
extern int movement_back_none[2];
extern int movement_random_moving_none[2];



extern int action_breath_none[2];
extern int action_preparation_none[2];

/*
typedef void (*CreateActions)(GAME_DATA* game_data,//for alloc
    int object_type,int object_index, //main object
    int* movement_type ,int* action_type ,int during_type, // types and sub types
    int affected_type,int affected_index, //sub object
    Vector2* position_pixels,Vector2 old_tile,Vector2 new_tile, //pos info
    float max_fill,float amount_full_anim,float speed);
*/
#endif