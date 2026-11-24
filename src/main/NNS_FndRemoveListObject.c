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

void NNS_FndRemoveListObject(List *l, u8 *obj)
{
    u32 off = l->offset;
    Link *k = (Link *)(obj + off);
    u8 *p = k->prev;
    u8 *n;

    if (p == 0) {
        l->head = k->next;
    } else {
        ((Link *)(p + off))->next = k->next;
    }
    n = k->next;
    if (n == 0) {
        l->tail = k->prev;
    } else {
        ((Link *)(n + l->offset))->prev = k->prev;
    }
    k->prev = 0;
    k->next = 0;
    l->count--;
}
