#include "RopeAPI.h"
 #include "GameMainStruct.h"
  #include "StructursStruct.h"
  #include "AllocatorAPI.h"
  #include "MiscScriptsAPI.h"
#include "AnimationsInitAPI.h"
#include "AnimationStruct.h"
#include "TexturStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include "GameMapsStruct.h"
  #include "AnimationsLogicAPI.h"
    #include "VoidAnimWorkAPI.h"
  #include "PlayerStruct.h"

void rope_spawn(MAIN* main)
{
    Rope* rope =main->game_main->game_data->struc->rope;
        main->game_main->game_data->struc->rope->pos->pos_rel=(Vector2){main->game_main->game_data->player->player_pos->position_tiles->pos_tiles.x+1,main->game_main->game_data->player->player_pos->position_tiles->pos_tiles.y};

    //rope->pos->pos_rel.x=
    main->game_main->game_data->maps->collision_map->grid[(int)rope->pos->pos_rel.x][(int)rope->pos->pos_rel.y]='r';
    vanim_append_anim_ptr_to_llist(main,rope->anim_ptr);
}
Rope* rope_create()
{
    Allocator* alloc = create_alloc(sizeof(Rope)+sizeof(RopePos)+sizeof(RopeInfo ));
    Rope* rope = alloc_alloc(alloc,sizeof(Rope));
    rope->alloc=alloc;
    rope->info=alloc_alloc(alloc,sizeof(RopeInfo ));
    rope->info->is_take = false;
    rope->pos=alloc_alloc(alloc,sizeof(RopePos));
    rope->texture=LoadTexture("Texturs/Tiles/rope.png");
    rope->anim=create_animation(rope->texture, AnimWidth, 4, 64, 64, (Rectangle){0, 0, 64, 64}, 8, alloc);
    rope->anim_ptr=&rope->anim;
    return rope;
}
void rope_draw(MAIN* main)
{
    Rope* rope =main->game_main->game_data->struc->rope;
    Vector2 pos_1 = main->game_main->game_data->maps->cells_map->cells[(int)rope->pos->pos_rel.x][(int)rope->pos->pos_rel.y]->positin;
    draw_animation(rope->anim_ptr,pos_1,64,64,0,0,WHITE);
}