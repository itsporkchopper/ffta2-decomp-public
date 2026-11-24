#include "types.h"
typedef struct { u8 pad[0x108]; void *list; } S;
extern void *List_Prepend(void *l);
void ItemIconRenderer_AddInstance(S *s)
{
    s->list = List_Prepend(s->list);
}
