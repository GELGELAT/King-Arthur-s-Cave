#ifndef PLAYER_STRUCTURS_INIT_API_H
#define PLAYER_STRUCTURS_INIT_API_H


#include "PlayerTypes.h"
#include "AllocatorType.h"

Player* create_player(Allocator* alloc,int start_posX,int start_posY);
#endif
