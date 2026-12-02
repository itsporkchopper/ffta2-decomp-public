#include "types.h"
typedef struct { u8 pad[0x108]; void *instances; } S;
extern void *List_Prepend(void *head, void *node);
void ItemIconRenderer_AddInstance(S *renderer, void *node)
{
    renderer->instances = List_Prepend(renderer->instances, node);
}
