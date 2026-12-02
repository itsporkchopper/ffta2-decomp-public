#include "types.h"
typedef struct { u8 pad[8]; s32 referenceCount; s32 key; u8 pad2[0x2c]; } E;
typedef struct { u8 pad[0xe8]; void *instances; s32 keyCounter; } O;
extern E *DropItemRenderer_FindFreeInstance(O *instances);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void *List_Prepend(void *list, void *node);
E *DropItemRenderer_CreateInstance(O *renderer)
{
    E *instance = DropItemRenderer_FindFreeInstance(renderer);
    if (instance != 0) {
        MI_CpuFill8(instance, 0, 0x38);
        renderer->keyCounter++;
        instance->key = renderer->keyCounter;
        instance->referenceCount++;
        renderer->instances = List_Prepend(renderer->instances, instance);
    }
    return instance;
}
