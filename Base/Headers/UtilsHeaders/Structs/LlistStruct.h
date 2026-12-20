#ifndef LLIST_STRUCTS_H
#define LLIST_STRUCTS_H
#include "stdio.h"
typedef struct Llist
{
    void* data;
    Llist* next;
    Llist*previous;
}Llist;

typedef struct 
{
    Llist* head;
    Llist* tail;
    size_t size;
} LlistManager;

#endif