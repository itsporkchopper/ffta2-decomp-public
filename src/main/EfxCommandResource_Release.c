#include "types.h"

typedef struct { u8 pad[0x2c]; void *commandResources[16]; } O;
extern void EfxCommandResource_ClearEntries(void *);
extern void Mem_FreeAny(void *);

void EfxCommandResource_Release(O *descriptor, s32 commandIndex)
{
    if (commandIndex >= 0x10) return;
    if (descriptor->commandResources[commandIndex] == 0) return;
    EfxCommandResource_ClearEntries(descriptor->commandResources[commandIndex]);
    Mem_FreeAny(descriptor->commandResources[commandIndex]);
    descriptor->commandResources[commandIndex] = 0;
}
