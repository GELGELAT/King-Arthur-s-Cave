#ifndef ALLOCATOR_API_H
#define ALLOCATOR_API_H
#include <stdlib.h>
#include "AllocatorType.h"





Allocator *create_alloc(size_t initial_size);

Allocator *growing_alloc(Allocator *alloc, size_t right_size);

void *alloc_alloc(Allocator *alloc, size_t right_size);

void destroy_allocator(Allocator *alloc);











#endif


