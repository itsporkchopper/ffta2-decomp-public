#include "types.h"
typedef struct { u8 pad[0x108]; void *list; } S;
extern void *List_Remove(void *l);
void ItemIconRenderer_RemoveInstance(S *s)
{
    s->list = List_Remove(s->list);
}
