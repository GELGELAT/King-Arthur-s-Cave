#include "GUIPlayerUpdaterAPI.h"
 
 #include "GameMainStruct.h"
 #include "PlayerStruct.h"
  #include "GUIMenusLogicAPI.h"
  #include "StructursStruct.h"

void gui_player_state_updater(MAIN* main)
{
    gui_player_stats_updater(main);
    gui_player_rope_updater(main);
}
void gui_player_rope_updater(MAIN* main)
{
    bool* menu = main->gui_main->gui_data->menus_info->is_menu_init;
    if(main->game_main->game_data->struc->rope->info->is_take==true&&!menu[MENU_WIN])
    {
        gui_menu_open(main,MENU_WIN,true,PAUSE_MODE);
        main->game_main->game_data->struc->rope->info->is_take =false;
    }
}
void gui_player_stats_updater(MAIN* main)
{
    gui_player_live_updater(main);
}
void gui_player_live_updater(MAIN* main)
{
    Player* player = main->game_main->game_data->player;
    bool* menu = main->gui_main->gui_data->menus_info->is_menu_init;
    if(player->player_stats->player_characteristics->heal_points<=0&&!menu[MENU_DIED])
    {
        gui_menu_open(main,MENU_DIED,true,PAUSE_MODE);
        player->player_stats->player_characteristics->heal_points =1;
    }
}