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

void NNS_FndAppendListObject(List *list, u8 *obj)
{
    Link *k;

    if (list->head == 0) {
        FndList_SetFirstObject(list, obj);
        return;
    }
    k = (Link *)(obj + list->offset);
    k->prev = list->tail;
    k->next = 0;
    ((Link *)(list->tail + list->offset))->next = obj;
    list->tail = obj;
    list->count++;
}
