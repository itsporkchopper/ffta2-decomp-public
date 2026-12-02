#include "efx_sequence_resource.h"

extern void MI_CpuFill8(void *, s32, s32);

u8 *EfxSequenceResource_BindCommandDescriptor(u8 *source, s32 sourceBytes)
{
    EfxCommandResource *commandResource = (EfxCommandResource *)(source + 4);
    s32 entryCount;
    gEfxCurrentSequenceResourceTable->descriptors[source[0]]->commandResources[source[1]] = commandResource;
    entryCount = commandResource->header.entryLimit;
    if (entryCount == 0) entryCount = 0x10;
    MI_CpuFill8(commandResource->entries, 0, entryCount * sizeof(*commandResource->entries));
    return source + sourceBytes;
}
