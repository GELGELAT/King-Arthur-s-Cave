#ifndef ALLOCATOR_STRUCT_H
#define ALLOCATOR_STRUCT_H
#include "stdio.h"
typedef struct Allocator
{
    char* memory; //работаем с чар для арефметических действий
    size_t size,used;
}Allocator;
typedef struct Allocators
{
    Allocator *alloc_data;
    Allocator *alloc_misc;
    Allocator* alloc_struct;
} Allocators;

#endif