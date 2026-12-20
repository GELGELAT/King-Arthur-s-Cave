#ifndef VOID_LINKED_LIST_H
#define VOID_LINKED_LIST_H
#include "Allocator.h"
#include <stdlib.h>
#include <stdbool.h>
typedef struct Llist Llist;

typedef struct Llist
{
    void* data;
    Llist* next;
    Llist*previous;
}Llist;

typedef struct {
    Llist* head;
    Llist* tail;
    size_t size;
} LlistManager;



Llist *llist_create(void *data);

LlistManager *llist_manager_create();

LlistManager *llist_append(LlistManager *lstm, void *data);

void llist_delete(Llist *lst, void (*del_data)(void *data));
//возращает из списка по ctx
void *llist_find(LlistManager *list_manager, bool (*match_fn)(void *data, void *ctx), void *ctx);
// удаляет из списка по ctx
void llist_find_and_delete(LlistManager *list_manager, bool (*match_fn)(void *data, void *ctx), void (*delete_fn)(void *data), void *match_ctx);
//проверяет каждый эл из списка если условие выполнино активирует иначе удалает
void llist_check_and_delete_or_activate(LlistManager *list_manager, bool (*match_fn)(void *ctx), void (*delete_fn)(void *ctx), void (*activate_fn)(void *ctx, void *ctx1, void *ctx2), void *ctx1, void *ctx2);
void llist_check_and_activate(LlistManager *list_manager, bool (*match_fn)(void *data, void *ctx1), void (*activate_fn)(void *data, void *ctx1, void *ctx2), void *ctx1, void *ctx2);


// проходит по каждому и выполняет
void llist_activate(LlistManager *list_manager, void (*activate_fn)(void *data, void *ctx1, void *ctx2), void *ctx1, void *ctx2);

void llist_deleter(LlistManager *list_manager, void (*delete_fn)(void *data));

void llist_match_true_0(void *ctx);

void llist_match_false_0(void *ctx);

#endif
