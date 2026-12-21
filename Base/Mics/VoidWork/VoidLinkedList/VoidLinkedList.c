#include "LlistAPI.h"
#include "LlistStruct.h"

Llist* llist_create(void* data)
{
    Llist* lst = malloc(sizeof(Llist));
    if (!lst) return NULL;
    lst->data=data;
    lst->next=NULL;
    lst->previous=NULL;
    return lst;
}
LlistManager* llist_manager_create()
{
    LlistManager* lstm = malloc(sizeof(LlistManager));
    if(!lstm)return NULL;
    lstm->head=llist_create(NULL);
    lstm->tail = llist_create(NULL);
    lstm->head->next=lstm->tail;
    lstm->head->previous = NULL;
    lstm->tail->previous = lstm->head;
    lstm->size=0;
    return lstm;

}
LlistManager* llist_append(LlistManager* lstm, void* data)
{
    Llist* nlst=llist_create(data);
    
    Llist* last_lst=lstm->tail->previous;
    last_lst->next=nlst;
    nlst->previous=last_lst;
    nlst->next=lstm->tail;
    lstm->tail->previous=nlst;
    lstm->size++;
    
    return lstm;
}
void llist_delete(Llist* lst,void(*del_data)(void* data))
{
    Llist* prev = lst->previous;
    Llist* next = lst->next;
    prev->next=next;
    next->previous=prev;
    if(del_data)
    {
        del_data(lst->data);
    }
    free(lst);

}

void* llist_find(LlistManager* list_manager, bool (*match_fn)(void* data, void* ctx), void* ctx)
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        void* data = current->data;
        current = current->next;
        if(match_fn(data,ctx))
        {
            return data;
        }
    }
    return NULL;
}
void llist_find_and_delete(LlistManager* list_manager
    ,bool (*match_fn)(void* data,void* ctx)
    ,void (*delete_fn)(void* data)
    , void* match_ctx)
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        void* data = current->data;
        Llist* temp = current;
        current = current->next;
        if(match_fn(data,match_ctx))
        {
            llist_delete(temp,delete_fn);
            list_manager->size--;
        }
    }
    
}

void llist_check_and_delete_or_activate(LlistManager* list_manager
    ,bool (*match_fn)(void* ctx)
    ,void (*delete_fn)(void* ctx)
    ,void (*activate_fn)(void* ctx, void* ctx1,void* ctx2)
    , void* ctx1,void* ctx2)
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        void* data = current->data;
        Llist* temp = current;
        current = current->next;
        if(match_fn(data))
        {
            activate_fn(data,ctx1,ctx2);
        }
        else
        {
            llist_delete(temp,delete_fn);
            list_manager->size--;
        }
    }
    
}
void llist_check_and_activate(LlistManager* list_manager
    ,bool (*match_fn)(void* data,void* ctx1)
    ,void (*activate_fn)(void* data, void* ctx1,void* ctx2), void* ctx1,void* ctx2)
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        void* data = current->data;
        current = current->next;
        if(match_fn(data,ctx1))
        {
            activate_fn(data,ctx1,ctx2);
        }
    }
    
}
void llist_activate(LlistManager* list_manager
    ,void (*activate_fn)(void* data, void* ctx1,void* ctx2), void* ctx1,void* ctx2)
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        void* data = current->data;
        current = current->next;
        activate_fn(data,ctx1,ctx2);
    }
    
}
void llist_deleter(LlistManager* list_manager,
    void (*delete_fn)(void* data))
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        Llist* temp = current;
        current = current->next;
        llist_delete(temp,delete_fn);
        list_manager->size--;
        
    }
    
}

void llist_destroy_manager(LlistManager* list_manager,
    void (*delete_fn)(void* data))
{
    Llist* start = list_manager->head->next;
    Llist* end = list_manager->tail;
    Llist* current=start;
    while (current!=end)
    {
        Llist* temp = current;
        current = current->next;
        llist_delete(temp,delete_fn);
        list_manager->size--;
        
    }
    free(list_manager->head);
    free(list_manager->tail);
    free(list_manager);
}