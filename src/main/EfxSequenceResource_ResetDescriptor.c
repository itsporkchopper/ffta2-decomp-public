#include "efx_sequence_resource.h"

void EfxSequenceResource_ResetDescriptor(EfxSequenceResourceDescriptor *descriptor, s32 resourceIndex)
{
    s32 i = 0;
    goto cond;
body:
    if (descriptor->commandResources[i] != 0) EfxCommandResource_Release(descriptor, i);
    i++;
cond:
    if (i < 0x10) goto body;
    EfxSequenceResource_InitDescriptor(descriptor);
    descriptor->header.resourceIndex = resourceIndex;
}
