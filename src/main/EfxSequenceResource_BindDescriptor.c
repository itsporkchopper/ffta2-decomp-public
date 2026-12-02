#include "efx_sequence_resource.h"

u8 *EfxSequenceResource_BindDescriptor(u8 *source)
{
    u32 resourceIndex = source[1];
    EfxSequenceResourceDescriptor *descriptor = (EfxSequenceResourceDescriptor *)(source + 4);
    s32 i = 0;
    descriptor->header.resourceIndex = resourceIndex;
    goto cond;
body:
    descriptor->commandResources[i] = 0;
    i++;
cond:
    if (i < 0x10) goto body;
    gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] = descriptor;
    gEfxCurrentSequenceResourceTable->count++;
    EfxSequenceResource_UpdateLastSelector(descriptor, 0);
    return source + 0x70;
}
