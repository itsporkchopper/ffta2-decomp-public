#include "types.h"
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x108]; N *instances; } O;
extern void Mem_Free(void *ptr);
extern void ItemIconRenderer_Destroy(void *renderer);
void ItemIconRenderer_DestroyOwned(O *renderer)
{
    N *instance = renderer->instances;
    N *nextInstance;
    goto c;
b:
    nextInstance = instance->next;
    Mem_Free(instance);
    instance = nextInstance;
c:
    if (instance != 0) goto b;
    ItemIconRenderer_Destroy(renderer);
    Mem_Free(renderer);
}
