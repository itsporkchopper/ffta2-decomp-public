#include "types.h"
typedef struct { u8 pad[0x108]; void *instances; } S;
extern void *List_Remove(void *head, void *node);
void ItemIconRenderer_RemoveInstance(S *renderer, void *node)
{
    renderer->instances = List_Remove(renderer->instances, node);
}
