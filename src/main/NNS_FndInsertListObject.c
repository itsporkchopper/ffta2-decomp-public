#include "types.h"
typedef struct { u8 *head; u8 *tail; u16 count; u16 offset; } List;
typedef struct { u8 *prev; u8 *next; } Link;
extern void NNS_FndAppendListObject(List *l, u8 *obj);
extern void NNS_FndPrependListObject(List *l, u8 *obj);
void NNS_FndInsertListObject(List *l, u8 *at, u8 *obj)
{
    Link *k; u8 *p; u32 off;
    if (at == 0) { NNS_FndAppendListObject(l, obj); return; }
    if (at == l->head) { NNS_FndPrependListObject(l, obj); return; }
    off = l->offset;
    k = (Link *)(obj + off);
    p = ((Link *)(at + off))->prev;
    k->prev = p;
    k->next = at;
    ((Link *)(p + off))->next = obj;
    ((Link *)(at + l->offset))->prev = obj;
    l->count++;
}
