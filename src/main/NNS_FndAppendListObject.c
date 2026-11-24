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

void NNS_FndAppendListObject(List *l, u8 *obj)
{
    Link *k;

    if (l->head == 0) {
        FndList_SetFirstObject(l, obj);
        return;
    }
    k = (Link *)(obj + l->offset);
    k->prev = l->tail;
    k->next = 0;
    ((Link *)(l->tail + l->offset))->next = obj;
    l->tail = obj;
    l->count++;
}
