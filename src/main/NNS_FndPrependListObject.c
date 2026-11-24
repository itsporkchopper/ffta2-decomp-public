#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct {
    u8 *prev;
    u8 *next;
} Link;

extern void FndList_SetFirstObject(List *l, u8 *obj);

void NNS_FndPrependListObject(List *list, u8 *obj)
{
    Link *link;

    if (list->head == 0) {
        FndList_SetFirstObject(list, obj);
        return;
    }
    link = (Link *)(obj + list->offset);
    link->prev = 0;
    link->next = list->head;
    ((Link *)(list->head + list->offset))->prev = obj;
    list->head = obj;
    list->count++;
}
