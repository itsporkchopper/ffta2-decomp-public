#include "types.h"
typedef struct { u8 *head; u8 *tail; u16 count; u16 offset; } List;
typedef struct { u8 *prev; u8 *next; } Link;
extern void NNS_FndAppendListObject(List *list, u8 *obj);
extern void NNS_FndPrependListObject(List *list, u8 *obj);
void NNS_FndInsertListObject(List *list, u8 *target, u8 *obj)
{
    Link *link; u8 *previousObject; u32 linkOffset;
    if (target == 0) { NNS_FndAppendListObject(list, obj); return; }
    if (target == list->head) { NNS_FndPrependListObject(list, obj); return; }
    linkOffset = list->offset;
    link = (Link *)(obj + linkOffset);
    previousObject = ((Link *)(target + linkOffset))->prev;
    link->prev = previousObject;
    link->next = target;
    ((Link *)(previousObject + linkOffset))->next = obj;
    ((Link *)(target + list->offset))->prev = obj;
    list->count++;
}
