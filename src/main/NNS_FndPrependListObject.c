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

void NNS_FndPrependListObject(List *l, u8 *obj)
{
    Link *k;

    if (l->head == 0) {
        FndList_SetFirstObject(l, obj);
        return;
    }
    k = (Link *)(obj + l->offset);
    k->prev = 0;
    k->next = l->head;
    ((Link *)(l->head + l->offset))->prev = obj;
    l->head = obj;
    l->count++;
}
