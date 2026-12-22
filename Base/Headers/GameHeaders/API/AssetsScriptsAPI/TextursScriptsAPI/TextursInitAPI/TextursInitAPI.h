#ifndef TEXTURS_INIT_API_H
#define TEXTURS_INIT_API_H
#include "TexturTypes.h"
#include "AllocatorType.h"
#include "GameMainTypes.h"

Texturs *create_texturs_struct(Allocator *alloc);

void texturs_init(MAIN* main);

void mics_items_textur_init(MAIN* main);

void equipment_textur_init(MAIN* main);

void enemies_textur_init(MAIN* main);

void player_textur_init(MAIN* main);

void tiles_textur_init(MAIN* main);
void effects_textur_init(MAIN* main);
#endif
