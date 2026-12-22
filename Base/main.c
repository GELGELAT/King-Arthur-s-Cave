#include "raylib.h"
#include <stdlib.h>
#include<time.h>
#include "GUIEnumType.h"

#include "GameMainStruct.h"
 
#include "GameMiscStruct.h"
 
#include "GUICreateAPI.h"
#include "InitializationLogicAPI.h"
#include "GUIMenusLogicAPI.h"
#include "GUIUpdaterAPI.h"
#include "GUIRenderAPI.h"
#include "UpdaterLogicAPI.h"
#include "RendererLogicAPI.h"

#include "GameAggregatorInitAPI.h"
#include "ClearGameDataAPI.h"

int main(void)
{
    srand((unsigned int)time(NULL));

    GAME_DATA*game_data = create_game_data();
    GAME_ANIM* game_anim = create_game_anim();
    GUI_MAIN* gui_main = gui_create_gui_main(40,20);
    GAME_MAIN* game_main= create_game_main();
    MAIN* main = malloc(sizeof(MAIN));
    main->is_game_init = false;
    main->is_game_create = true;
    main->sys_mode=START_MODE;
    game_main->game_data=game_data;
    game_main->game_anim=game_anim;
    main->game_main=game_main;
    main->gui_main=gui_main;
    
    WINDOW_INIT(game_data,gui_main);
    gui_menu_open(main,MENU_START,true,START_MODE);
    while (!WindowShouldClose())
    {
        switch (main->sys_mode)
        {
            case START_MODE:
                GUI_UPDATE(gui_main);
                BeginDrawing();
                    ClearBackground(BLACK);
                    GUI_DRAW(gui_main);
                EndDrawing();
                if(gui_main->gui_data->current_menu==MENU_GAME&&main->is_game_init==false)
                {
                    main->is_game_init=true;
                    GAME_INIT(game_data,50,50,64,game_anim);  
                }
                else if(main->is_game_create==false)
                {
                    game_data = create_game_data();
                    game_anim = create_game_anim();
                    main->game_main->game_anim=game_anim;
                    main->game_main->game_data=game_data;
                    game_data->misc->monitor_size->monitor_width = gui_main->gui_data->screen_info->screen_size->screen_width;
                    game_data->misc->monitor_size->monitor_height = gui_main->gui_data->screen_info->screen_size->screen_height;
                    main->is_game_create= true;
                }
                break;
            case GAME_MODE:
                GAME_UPDATE(game_data,game_anim);
                GUI_UPDATE(gui_main);
                BeginDrawing();
                    BeginMode2D(game_data->misc->camera);
                        ClearBackground(BLACK);
                        GAME_DRAW(game_data,game_anim);
                    EndMode2D();
                    GUI_DRAW(gui_main);
                EndDrawing();
                
                break;
            case PAUSE_MODE:
                GUI_UPDATE(gui_main);
                BeginDrawing();
                    BeginMode2D(game_data->misc->camera);
                        ClearBackground(BLACK);
                        GAME_DRAW(game_data,game_anim);
                    EndMode2D();
                    GUI_DRAW(gui_main);
                EndDrawing();
                if(main->sys_mode==START_MODE)
                {
                    clear_all_data_anim(main);
                }
                break;
            case EXIT_MODE:
                return 0;
        }
        
        
    }
    CloseWindow();
    
}

