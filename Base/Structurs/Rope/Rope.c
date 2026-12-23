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
    #include "TextursLogicAPI.h"
void rope_spawn(MAIN* main)
{
    Rope* rope =main->game_main->game_data->struc->rope;
    int pos_x,pos_y;
    bool pos_find = false;
    char** col_map = main->game_main->game_data->maps->collision_map->grid;
 int tilesX = main->game_main->game_data->maps->cells_map->tilesX;
    int tilesY = main->game_main->game_data->maps->cells_map->tilesY;
        float items_spawn_zones[4][2] = {{0,0.15},{0.15,0.1},{0.25,0.1},{0.35}};
    CellsMap* map =main->game_main->game_data->maps->cells_map;

    Vector2 rand_pos;
    while (!pos_find)
                    {
                        rand_pos = rand_pos_within(tilesX,tilesY,items_spawn_zones[0][1],items_spawn_zones[0][0],0);
                        pos_x = rand_pos.x;
                        pos_y = rand_pos.y;
                        if (col_map[pos_x][pos_y] != 'w'&&col_map[pos_x][pos_y] != 'p'&& col_map[pos_x][pos_y] != 'b')
                        {
                            if (col_map[pos_x][pos_y] == 'w')
                            {
                                col_map[pos_x][pos_y] = 'f';
                                map->cells[pos_x][pos_y]->objects[0] = textur(FLOOR_ASSET,-1);
                            }
                            pos_find = true;
                        }
                    }
        main->game_main->game_data->struc->rope->pos->pos_rel=(Vector2){rand_pos.x+1,rand_pos.y};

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