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

void NNS_FndRemoveListObject(List *list, u8 *obj)
{
    u32 off = list->offset;
    Link *k = (Link *)(obj + off);
    u8 *prev = k->prev;
    u8 *n;

    if (prev == 0) {
        list->head = k->next;
    } else {
        ((Link *)(prev + off))->next = k->next;
    }
    n = k->next;
    if (n == 0) {
        list->tail = k->prev;
    } else {
        ((Link *)(n + list->offset))->prev = k->prev;
    }
    k->prev = 0;
    k->next = 0;
    list->count--;
}
