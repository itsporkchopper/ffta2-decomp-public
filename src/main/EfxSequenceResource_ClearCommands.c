#include "efx_sequence_resource.h"

extern void Mem_FreeAny(void *);

void EfxSequenceResource_ClearCommands(EfxSequenceResourceDescriptor *descriptor)
{
    s32 i = 0;
    goto cond;
body:
    if (descriptor->commandResources[i] != 0) {
        EfxCommandResource_ClearEntries(descriptor->commandResources[i]);
        Mem_FreeAny(descriptor->commandResources[i]);
        descriptor->commandResources[i] = 0;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
