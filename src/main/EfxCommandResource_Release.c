#include "efx_sequence_resource.h"

extern void Mem_FreeAny(void *);

void EfxCommandResource_Release(EfxSequenceResourceDescriptor *descriptor, s32 commandIndex)
{
    if (commandIndex >= 0x10) return;
    if (descriptor->commandResources[commandIndex] == 0) return;
    EfxCommandResource_ClearEntries(descriptor->commandResources[commandIndex]);
    Mem_FreeAny(descriptor->commandResources[commandIndex]);
    descriptor->commandResources[commandIndex] = 0;
}
