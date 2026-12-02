#include "efx_sequence_resource.h"

extern void Mem_FreeAny(void *);

void EfxSequenceResource_Release(s32 resourceIndex)
{
    EfxSequenceResourceDescriptor *descriptor = gEfxCurrentSequenceResourceTable->descriptors[resourceIndex];
    if (descriptor == 0) return;
    EfxSequenceResource_ClearCommands(descriptor);
    Mem_FreeAny(descriptor);
    gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] = 0;
    gEfxCurrentSequenceResourceTable->count--;
}
