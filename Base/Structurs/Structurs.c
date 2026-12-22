#include "StructursAPI.h"
#include "RopeAPI.h"
 #include "GameMainStruct.h"
  #include "StructursStruct.h"
  #include "AnimationsLogicAPI.h"
void structurs_init(MAIN* main)
{

    main->game_main->game_data->struc->rope=rope_create();
 
}
void structurs_spawn(MAIN* main)
{
    rope_spawn(main);

}
void structurs_draw(MAIN* main)
{
    rope_draw( main);

}