#ifndef ACTION_STRUCTURS_INIT_API_H
#define ACTION_STRUCTURS_INIT_API_H

#include "raylib.h"
#include "AllocatorType.h"
#include "ActionTypes.h"
#include "GameMapsTypes.h"

ActionsMap* create_action_map(int tilesX,int tilesY);


Action* create_action(int flow,int object_type,int object_index,int* movement_type ,int* action_type ,int during_type,int affected_type,int affected_index,
    Vector2* position_pixels,Vector2 old_tile,Vector2 new_tile,float max_fill,float amount_full_anim,float speed);
#endif
