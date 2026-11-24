#include "types.h"
typedef struct { u8 pad[0x108]; void *instances; } S;
extern void *List_Remove(void *l);
void ItemIconRenderer_RemoveInstance(S *renderer)
{
    renderer->instances = List_Remove(renderer->instances);
}
