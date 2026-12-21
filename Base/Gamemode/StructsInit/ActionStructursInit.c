#include "ActionStructursInitAPI.h"
#include "LlistAPI.h"
#include "GameMapsStruct.h"
#include "ActionStruct.h"
#include "AllocatorAPI.h"

ActionsMap* create_action_map(int tilesX,int tilesY)
{
    Allocator* alloc = create_alloc(sizeof(ActionsMap)+sizeof(char*)*tilesX+sizeof(char)*tilesY*tilesX);
    ActionsMap* actions_map = alloc_alloc(alloc,sizeof(ActionsMap));
    actions_map->alloc=alloc;
    LlistManager* actions_main_queue= llist_manager_create();
    LlistManager*actions_effects_queue= llist_manager_create();
    actions_map->actions_main_queue=actions_main_queue;
    actions_map->actions_effects_queue =actions_effects_queue;

    char** tiles_map = alloc_alloc(alloc,sizeof(char*)*tilesX);
    for (int i=0;i<tilesX;i++)
    {
        tiles_map[i] = alloc_alloc(alloc,sizeof(char)*tilesY);
        for (int j=0;j<tilesY;j++)
        {
            tiles_map[i][j]='0';
        }
    }
    actions_map->tiles_glow =tiles_map;
    actions_map->current_state=0;
    return actions_map;
}

Action* create_action(int flow,int object_type,int object_index,int* movement_type ,int* action_type ,int during_type,int affected_type,int affected_index,
    Vector2* position_pixels,Vector2 old_tile,Vector2 new_tile,float max_fill,float amount_full_anim,float speed)
{
    Allocator* alloc = create_alloc(sizeof(Action)
    +sizeof(Action)+sizeof(ActionMainInfo)+sizeof(ActionMiscInfo)
    +sizeof(ActionObjectInfo)+sizeof(ActionPos)+sizeof(ActionQueueInfo));
    Action* action = alloc_alloc(alloc,sizeof(Action));
    action->flow = flow;
    ActionMainInfo*main =alloc_alloc(alloc,sizeof(ActionMainInfo));
    action->main =main;
    action->main->action_type =action_type;
    action->main->during_type =during_type;
    action->main->movement_type =movement_type;
    action->main->action_type =action_type;
    ActionMiscInfo *misc =alloc_alloc(alloc,sizeof(ActionMiscInfo));
    action->misc=misc;
    action->misc->current_fill=0;
    action->misc->current_state=0;
    action->misc->max_fill=max_fill;
    action->misc->speed=speed;
    ActionObjectInfo*object =alloc_alloc(alloc,sizeof(ActionObjectInfo));
    action->object=object;
    action->object->object_index =object_index;
    action->object->object_type =object_type;
    action->object->affected_type=affected_type;
    action->object->affected_index =affected_index;
    ActionPos *pos =alloc_alloc(alloc,sizeof(ActionPos));
    action->pos=pos;
    action->pos->position_pixels =position_pixels;
    action->pos->old_tile=old_tile;
    action->pos->new_tile=new_tile;
    ActionQueueInfo *queue =alloc_alloc(alloc,sizeof(ActionQueueInfo));
    action->queue=queue;
    action->queue->beginning_action= NULL;
    action->queue->ending_action =NULL;
    action->misc->amount_full_moves = amount_full_anim;
    action->alloc = alloc;
    return action;
}