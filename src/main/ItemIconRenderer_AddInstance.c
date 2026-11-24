#include "types.h"
typedef struct { u8 pad[0x108]; void *instances; } S;
extern void *List_Prepend(void *l);
void ItemIconRenderer_AddInstance(S *renderer)
{
    renderer->instances = List_Prepend(renderer->instances);
}
