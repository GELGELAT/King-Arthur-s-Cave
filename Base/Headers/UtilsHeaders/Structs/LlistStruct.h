#ifndef LLIST_STRUCTS_H
#define LLIST_STRUCTS_H
typedef struct Llist
{
    void* data;
    Llist* next;
    Llist*previous;
}Llist;

typedef struct LlistManager
{
    Llist* head;
    Llist* tail;
    size_t size;
} LlistManager;

#endif