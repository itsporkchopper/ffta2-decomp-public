#include "types.h"
typedef struct N { struct N *next; u8 pad[8]; u32 iconKey; } N;
typedef struct { u8 pad[0x104]; void *loadedResources; N *instances; } S;
typedef struct { u8 pad[8]; S *renderer; } O;
extern void *List_FindByKey(void *node, u32 key);
extern void ItemIconInstance_UpdateProjectedPosition(N *n);
extern void ItemIconRenderer_DrawInstance(void *resource, N *n);
#pragma opt_propagation off
void ItemIconRenderer_DrawTask(O *task)
{
    N *instance;
    S *renderer = task->renderer;
    void *resource;
    instance = renderer->instances;
    goto cond;
body:
    resource = List_FindByKey(renderer->loadedResources, (u16)instance->iconKey);
    if (resource != 0) {
        ItemIconInstance_UpdateProjectedPosition(instance);
        ItemIconRenderer_DrawInstance(resource, instance);
    }
    instance = instance->next;
cond:
    if (instance != 0) goto body;
}
