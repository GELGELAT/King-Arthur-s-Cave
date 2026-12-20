#ifndef ALLOCATOR_STRUCT_H
#define ALLOCATOR_STRUCT_H
#include "stdio.h"
typedef struct allocator
{
    char* memory; //работаем с чар для арефметических действий
    size_t size,used;
}Allocator;


#endif