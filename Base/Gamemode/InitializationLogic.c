#include "InitializationLogicAPI.h"

#include "GameMainStruct.h"
#include "GameMiscStruct.h"
#include "GUIMainStruct.h"
#include "AllocatorStruct.h"
#include "GameMapsStruct.h"
#include "AssetsLogicEnumsTypes.h"
#include "FogLogicAPI.h"
#include "EnemyLogicAPI.h"
#include "PlayerStruct.h"
#include "TextursInitAPI.h"
#include "AnimationsInitAPI.h"
#include "PlayerAnimationsAPI.h"
#include "ActionsTilesLogicAPI.h"
#include "StructursInitAPI.h"
#include "MiscScriptsAPI.h"
#include "GeneratorsAPI.h"
#include "TextursLogicAPI.h"
#include "EnemyMiscAPI.h"
#include "ItemMiscAPI.h"

void WINDOW_INIT(GAME_DATA* game_data, GUI_MAIN* gui_main)
{
    window_init(game_data,gui_main);
}
void GAME_INIT(GAME_DATA* game_data,int tilesX, int tilesY, int tileSize,GAME_ANIM* game_anim)
{
    game_data_init(game_data,tilesX,tilesY,tileSize,game_anim);
}
void game_data_init(GAME_DATA* game_data,int tilesX, int tilesY, int tileSize,GAME_ANIM* game_anim)
{
    structurs_init(game_data,game_anim,tilesX,  tilesY,  tileSize);
    cave_init(game_data);
    spawn_pos_init(game_data);
    map_objects_init(game_data);
    items_init(game_data,game_anim);
    enemy_init(game_data,game_anim);
    fog_init(game_data);
    player_review(game_data);
    enemies_finding(game_data,game_anim);
}
void window_init(GAME_DATA* game_data,GUI_MAIN* gui_main)
{
    InitWindow(800,600,"tishanooboos");
    
    //ToggleFullscreen();
    int monitor_width = GetScreenWidth();
    int monitor_height = GetScreenHeight();
    
    SetTargetFPS(60);
    game_data->misc->monitor_size->monitor_width = monitor_width;
    game_data->misc->monitor_size->monitor_height = monitor_height;
    gui_main->gui_data->screen_info->screen_size->screen_height=monitor_height;
    gui_main->gui_data->screen_info->screen_size->screen_width=monitor_width;
    gui_main->gui_data->screen_info->cell_size->cell_width = (float)gui_main->gui_data->screen_info->screen_size->screen_width/gui_main->gui_data->screen_info->div_factor->col;
    gui_main->gui_data->screen_info->cell_size->cell_height = (float)gui_main->gui_data->screen_info->screen_size->screen_height/gui_main->gui_data->screen_info->div_factor->raw;
    
}

void anim_speed_init(GAME_DATA* game_data,float player_speed_move)
{
    
}

void structurs_init(GAME_DATA* game_data,GAME_ANIM* game_anim,int tilesX, int tilesY, int tileSize)
{
    texturs_init(game_anim);
    anim_init(game_anim);
    //init_equipment_animations(game_data,game_anim);
    create_animations(game_data,game_anim);
    player_init( game_data);
    player_anim_init(game_data,game_anim);
    
    cells_map_init(game_data, tilesX,  tilesY,  tileSize);
    collision_map_init(game_data);
    action_map_init(game_data);
    camera_init(game_data);
    enemy_map_init(game_data); 
    path_init(game_data);
    items_map_init(game_data);
    init_actions_tiles_queue(game_data,game_anim);

    

}
void anim_init(GAME_ANIM* game_anim)
{
    game_anim->animations = create_animations_struct(game_anim->anim_alloc);
}

void path_init(GAME_DATA* game_data)
{
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    Path* path = create_path_structur(game_data->allocators->alloc_misc,tilesX,tilesY);
    game_data->misc->path = path; 
    
}
void items_map_init(GAME_DATA* game_data)
{
    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    ItemsMap* map = create_items_map(game_data->allocators->alloc_data,tilesX,tilesY);
    game_data->maps->items_map = map;
}

void allcator_init(GAME_DATA* game_data)
{
    
}

void player_init(GAME_DATA* game_data)
{
    Player* player = create_player(game_data->allocators->alloc_data,game_data->misc->monitor_size->monitor_width/2,game_data->misc->monitor_size->monitor_height/2);
    game_data->player = player;
    
}

void cells_map_init(GAME_DATA* game_data,int tilesX, int tilesY, int tileSize)
{
    CellsMap* cells_map = create_cells_map(game_data->allocators->alloc_data,tilesX,tilesY,tileSize);
    
    game_data->maps->cells_map = cells_map;
    raw_initialization_cells(game_data->allocators->alloc_data,game_data->maps->cells_map);
    
}

void camera_init(GAME_DATA* game_data)
{
    Camera2D camera = { 0 };
    camera.target = game_data->player->player_pos->position_pixels->pos_pixels;;
    camera.offset = (Vector2){ game_data->misc->monitor_size->monitor_width/2.0f, game_data->misc->monitor_size->monitor_height/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    game_data->misc->camera = camera;
    
}

void spawn_pos_init(GAME_DATA* game_data)
{
    int dx[] = {0,0,1,1,1,0,-1,-1,-1};
    int dy[] = {0,-1,-1,0,1,1,1,0,-1};

    char** map = game_data->maps->collision_map->grid;

    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    int start_tile_x = rand_num_within((int)(tilesX*0.4),(int)(tilesX*0.6));
    int start_tile_y = rand_num_within((int)(tilesY*0.4),(int)(tilesY*0.6));
    
    for (int i = 0;i<9;i++)
    {
        map[start_tile_x+dx[i]][start_tile_y+dy[i]] = 'f';
    }
    game_data->maps->collision_map->grid[start_tile_x][start_tile_y] = 'p';
    Vector2 start_pos_tiles = {start_tile_x,start_tile_y};
    Vector2 start_pos_pixels = {game_data->maps->cells_map->cells[start_tile_x][start_tile_y]->positin.x+game_data->maps->cells_map->tileSize/2,game_data->maps->cells_map->cells[start_tile_x][start_tile_y]->positin.y+game_data->maps->cells_map->tileSize/2};
    game_data->player->player_pos->position_pixels->pos_pixels = start_pos_pixels;
    game_data->player->player_pos->position_tiles->pos_tiles = start_pos_tiles;

    
}

void collision_map_init(GAME_DATA* game_data)
{

    CollisionMap* map = create_collision_map(game_data->allocators->alloc_data,game_data->maps->cells_map->tilesX,game_data->maps->cells_map->tilesY);
    game_data->maps->collision_map = map;
}
void action_map_init(GAME_DATA* game_data)
{

    ActionsMap* map = create_action_map(game_data->allocators->alloc_data,game_data->maps->cells_map->tilesX,game_data->maps->cells_map->tilesY);
    game_data->maps->actins_map = map;
}
void fog_init(GAME_DATA* game_data)
{
    FogMap* fog_map = create_fog_map(game_data->allocators->alloc_data,game_data->maps->cells_map->tilesX,game_data->maps->cells_map->tilesY);
    game_data->maps->fog_map = fog_map;
    map_in_fog(game_data);

}

void cave_init(GAME_DATA* game_data)
{
    generate_cave_cellular_smoothing(game_data);

}

void map_objects_init(GAME_DATA* game_data)
{

    char** collision_map = game_data->maps->collision_map->grid;
    CellsMap* objects_map = game_data->maps->cells_map;

    int tilesX = game_data->maps->cells_map->tilesX;
    int tilesY = game_data->maps->cells_map->tilesY;
    for (int x = 0; x < tilesX; x++)
    {
        for (int y = 0; y < tilesY; y++)
        {
            if (collision_map[x][y] == 'f')
            {
                char* floor_t = textur(FLOOR_TEXTUR,-1);
                objects_map->cells[x][y]->objects[0] = floor_t;
            }
            else if (collision_map[x][y] == 'w')
            {
                char* wall_t = textur(WALL_TEXTUR,-1);
                objects_map->cells[x][y]->objects[0] = wall_t;
            }
            else if (collision_map[x][y] == 'p')
            {
                char* floor_t = textur(FLOOR_TEXTUR,-1);
                objects_map->cells[x][y]->objects[0] = floor_t;
                objects_map->cells[x][y]->objects[1] = textur(PLAYER_TEXTUR,-1);
            }
            else if (collision_map[x][y] == 'b')
            {
                char* wall_t = textur(WALL_TEXTUR,-1);
                objects_map->cells[x][y]->objects[0] = wall_t;
            }
        }
    }
    //print_objects_map(game_data);
}

void enemy_map_init(GAME_DATA* game_data)
{
    EnemyMap* map = create_enemy_map(game_data->allocators->alloc_misc,10,game_data->maps->cells_map->tilesX,game_data->maps->cells_map->tilesY);
    game_data->maps->enemy_map = map;
}

void enemy_init(GAME_DATA* game_data,GAME_ANIM* game_anim)
{
    int posX = game_data->player->player_pos->position_tiles->pos_tiles.x;
    int posY = game_data->player->player_pos->position_tiles->pos_tiles.y;
   //spawn_enemy(game_anim,game_data,posX+1,posY,enemy_indexes,2,1);
    // spawn_enemy(game_anim,game_data,posX+1,posY,enemy_indexes,0,0);
    //spawn_enemy(game_anim,game_data,posX+1,posY+1,enemy_indexes,0,1);
   // spawn_enemy(game_anim,game_data,posX+1,posY-1,enemy_indexes,1,1);
   //spawn_enemy(game_anim,game_data,posX-1,posY+1,enemy_indexes,2,1);
   // spawn_enemy(game_anim,game_data,posX+1,posY-1,enemy_indexes,3,0);
    
  enemies_rand_spawn(game_data,game_anim);

                
}
void items_init(GAME_DATA* game_data,GAME_ANIM* game_anim)
{   





  //  spawn_item(game_data,game_anim,posX-1,posY-1,textur(WEAPON_ASSET,1));
  //  spawn_item(game_data,game_anim,posX-1,posY+1,textur(WEAPON_ASSET,0));
   // spawn_item(game_data,game_anim,posX+1,posY+1,textur(WEAPON_ASSET,2));
   // spawn_item(game_data,game_anim,posX+1,posY-1,textur(WEAPON_ASSET,3));

    equipments_rand_spawn(game_data,game_anim);

}