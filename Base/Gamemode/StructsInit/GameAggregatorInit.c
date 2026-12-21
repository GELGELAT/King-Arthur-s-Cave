#include "GameAggregatorInitAPI.h"

GAME_DATA* create_game_data()
{
    Allocator* alloc = create_alloc(1024*1024);
    Allocator* alloc_struct = create_alloc(1024);
    Allocator* alloc_path = create_alloc(1024*1024);
   
    GAME_DATA* game_data = alloc_alloc(alloc_struct,sizeof(GAME_DATA));
    Maps* maps = alloc_alloc(alloc_struct,sizeof(Maps));
    Allocators* allocs = alloc_alloc(alloc_struct,sizeof(Allocators));
    Misc* misc = alloc_alloc(alloc_struct,sizeof(Misc));
    
    game_data->maps = maps;
    game_data->allocators = allocs;
    game_data->misc = misc;
    game_data->misc->monitor_size = alloc_alloc(alloc_struct,sizeof(MonitorSize));
    game_data->allocators->alloc_data = alloc; 
    game_data->allocators->alloc_misc = alloc_path; 
    game_data->allocators->alloc_struct=alloc_struct;
    game_data->is_game_init=false;
    return game_data;
}

GAME_ANIM* create_game_anim()
{
    Allocator* alloc = create_alloc(1024*64);
    Allocator* alloc_struct = create_alloc(64*64);
    GAME_ANIM* game_anim = alloc_alloc(alloc_struct,sizeof(GAME_ANIM));
    Animations* animations = alloc_alloc(alloc_struct,sizeof(Animations));
    Texturs* texturs = alloc_alloc(alloc_struct,sizeof(Texturs));
    AnimationMaps* maps = alloc_alloc(alloc_struct,sizeof(AnimationMaps));
    game_anim->anim_alloc =alloc;
    game_anim->alloc_struct =alloc_struct;
    game_anim->animations = animations;
    game_anim->texturs = texturs;
    game_anim->maps = maps;
    AnimationMainMap * animation_main_map = create_animation_main_map(game_anim);
    game_anim->maps->animation_main_map = animation_main_map;
    
    return game_anim;
}

GAME_MAIN* create_game_main()
{
    Allocator* alloc = create_alloc(sizeof(GAME_MAIN));
    GAME_MAIN* main = alloc_alloc(alloc,sizeof(GAME_MAIN));
    main->alloc=alloc;
    return main;
}