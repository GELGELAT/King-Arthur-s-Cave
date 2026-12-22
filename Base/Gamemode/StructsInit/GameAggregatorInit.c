#include "GameAggregatorInitAPI.h"
#include "AllocatorAPI.h"
#include "AllocatorStruct.h"
#include "GameMainStruct.h"
#include "GameMapsStruct.h"
#include "GameMiscStruct.h"
#include "AnimationStruct.h"
#include "PlayerStruct.h"
#include "TexturStruct.h"
#include "AnimationStructursInitAPI.h"
#include "StructursStruct.h"

GAME_DATA* create_game_data()
{
    
    Allocator* alloc_data = create_alloc(1024);
    Allocator* alloc_struct = create_alloc(1024);
    Allocator* alloc_path = create_alloc(1024);
    Allocator* alloc = create_alloc(sizeof(GAME_DATA)+sizeof(Maps)+sizeof(Allocators)+sizeof(Misc)+sizeof(MonitorSize)+sizeof(Structurs ));
    GAME_DATA* game_data = alloc_alloc(alloc,sizeof(GAME_DATA));
    

    game_data->alloc=alloc;
    Maps* maps = alloc_alloc(alloc,sizeof(Maps));
    Allocators* allocs = alloc_alloc(alloc,sizeof(Allocators));
    Misc* misc = alloc_alloc(alloc,sizeof(Misc));
    game_data->struc=alloc_alloc(alloc,sizeof(Structurs ));
    game_data->maps = maps;
    game_data->allocators = allocs;
    game_data->misc = misc;
    game_data->misc->monitor_size = alloc_alloc(alloc,sizeof(MonitorSize));
    game_data->allocators->alloc_data = alloc_data; 
    game_data->allocators->alloc_misc = alloc_path; 
    game_data->allocators->alloc_struct=alloc_struct;
    return game_data;
}

GAME_ANIM* create_game_anim()
{
    Allocator* alloc_anim = create_alloc(1024*64);
    Allocator* alloc_struct = create_alloc(64*64);
    Allocator* alloc = create_alloc(sizeof(GAME_ANIM)+sizeof(Animations)+sizeof(Texturs)+sizeof(AnimationMaps)+sizeof(AnimationMainMap));
    
    GAME_ANIM* game_anim = alloc_alloc(alloc,sizeof(GAME_ANIM));
    game_anim->alloc=alloc;
    Animations* animations = alloc_alloc(alloc,sizeof(Animations));
    Texturs* texturs = alloc_alloc(alloc,sizeof(Texturs));
    AnimationMaps* maps = alloc_alloc(alloc,sizeof(AnimationMaps));
    game_anim->anim_alloc =alloc_anim;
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