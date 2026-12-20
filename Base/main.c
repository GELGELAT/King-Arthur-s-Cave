#include <stdlib.h> 
#include "raylib.h"


#include "Allocator.h"
#include "gui_struct.h"

#include "structurs.h"
#include "UpdaterLogic.h"
#include "RendererLogic.h"
#include "GUIRender.h"

#include "InitializationLogic.h"
#include "GUIInitializationLogic.h"
 ///////



#include <stdio.h>
#include <time.h>





int main(void)
{
    srand((unsigned int)time(NULL));
    GAME_DATA* game_data = create_game_data();
    GAME_ANIM* game_anim = create_game_anim();
    GUI_MAIN* gui_main = gui_create_gui_main(40,20);
    GAME_MAIN* game_main= create_game_main();
    game_main->game_data=game_data;
    game_main->game_anim=game_anim;
    WINDOW_INIT(game_data,gui_main);
    GUI_START_INIT(gui_main);
    
    while (!WindowShouldClose())
    {
        switch (gui_main->gui_data->current_menu)
        {
            case MODE_START:
                GUI_UPDATE(gui_main);
                BeginDrawing();
                    ClearBackground(BLACK);
                    GUI_DRAW(gui_main);
                EndDrawing();
                if(gui_main->gui_data->current_menu==MODE_GAME&&game_data->is_game_init==false)
                {
                    game_data->is_game_init=true;
                    GAME_INIT(game_data,50,50,64,game_anim);
                    GUI_GAME_INIT(gui_main,game_main);
                }
                break;
            case MODE_GAME:
                GUI_UPDATE(gui_main);
                GAME_UPDATE(game_data,game_anim,gui_main);
                BeginDrawing();
                    BeginMode2D(game_data->misc->camera);
                        ClearBackground(BLACK);
                        GAME_DRAW(game_data,game_anim);
                    EndMode2D();
                    GUI_DRAW(gui_main);
                EndDrawing();
                break;
            case MODE_EXIT:
                return 0;
        }
        
        
    }
    CloseWindow();
    
}

