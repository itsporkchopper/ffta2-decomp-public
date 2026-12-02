#include "efx_sequence_resource.h"

extern void *Mem_AllocByCategory(s32, s32);

EfxCommandResource *EfxCommandResource_GetOrCreate(EfxSequenceResourceDescriptor *descriptor, s32 commandIndex)
{
    EfxCommandResource *resource;

    if (commandIndex != 0) {
        if (descriptor->commandResources[commandIndex] != 0) return descriptor->commandResources[commandIndex];
        goto alloc;
    } else {
        commandIndex = 0;
        goto cond;
body:
        if (descriptor->commandResources[commandIndex] == 0) {
alloc:
            resource = Mem_AllocByCategory(0x54, 0);
            descriptor->commandResources[commandIndex] = resource;
            if (resource == 0) return 0;
            EfxCommandResource_Init(resource);
            EfxCommandResource_Reset(descriptor->commandResources[commandIndex], commandIndex);
            return descriptor->commandResources[commandIndex];
        }
        commandIndex++;
cond:
        if (commandIndex < 0x10) goto body;
    }
    return 0;
}
