#ifndef RENDERERLOGIC_H
#define RENDERERLOGIC_H
#include "structurs.h"


#include "AssetsLogic.h"
#define SMALL_TYPE 0
#define MEDIUM_TYPE 1
#include "RendererEntities.h"
#include "RendererItems.h"
#include "RendererMap.h"
#include "RendererActionsTiles.h"

void GAME_DRAW(GAME_DATA *game_data, GAME_ANIM *game_anim);

void game_draw(GAME_DATA *game_data, GAME_ANIM *game_anim);

#endif

