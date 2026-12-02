#include "efx_sequence_resource.h"

extern void *Mem_AllocByCategory(s32, s32);

EfxSequenceResourceDescriptor *EfxSequenceResource_GetOrCreate(s32 resourceIndex)
{
    EfxSequenceResourceDescriptor *descriptor;
    if (resourceIndex != 0) {
        descriptor = gEfxCurrentSequenceResourceTable->descriptors[resourceIndex];
        if (descriptor != 0) return descriptor;
        goto alloc;
    } else {
        resourceIndex = 1;
        goto cond;
body:
        if (gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] == 0) {
alloc:
            descriptor = Mem_AllocByCategory(sizeof(*descriptor), 0);
            if (descriptor == 0) return 0;
            EfxSequenceResource_InitDescriptor(descriptor);
            EfxSequenceResource_ResetDescriptor(descriptor, resourceIndex);
            gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] = descriptor;
            gEfxCurrentSequenceResourceTable->count++;
            return descriptor;
        }
        resourceIndex++;
cond:
        if (resourceIndex < 0x80) goto body;
    }
    return 0;
}
