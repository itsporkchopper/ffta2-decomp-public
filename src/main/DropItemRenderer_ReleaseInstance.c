#include "types.h"
typedef struct { u8 pad[8]; s32 referenceCount; u8 pad2[0x24]; void *animationTask; } E;
typedef struct { u8 pad[0xe8]; void *instances; } O;
extern void *List_Remove(void *list, void *node);
extern void Task_Kill(void *task);
void DropItemRenderer_ReleaseInstance(O *renderer, E *instance)
{
    if (--instance->referenceCount > 0) return;
    renderer->instances = List_Remove(renderer->instances, instance);
    instance->referenceCount = 0;
    if (instance->animationTask == 0) return;
    Task_Kill(instance->animationTask);
    instance->animationTask = 0;
}
