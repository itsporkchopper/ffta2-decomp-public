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

void FndList_SetFirstObject(List *l, u8 *obj)
{
    u32 off = l->offset;

    ((Link *)(obj + off))->next = 0;
    ((Link *)(obj + off))->prev = 0;
    l->head = obj;
    l->tail = obj;
    l->count++;
}
