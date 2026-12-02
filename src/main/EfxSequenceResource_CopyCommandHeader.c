#include "efx_sequence_resource.h"

extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_CopyCommandHeader(u8 *source, s32 sourceBytes)
{
    EfxCommandResource *commandResource = EfxSequenceResource_GetOrCreateCommand(source[0], source[1]);
    if (commandResource == 0) return 0;
    MI_CpuCopy8(source + 4, &commandResource->header, 4);
    MI_CpuCopy8(source + 8, commandResource->header.transformResourceIds,
        commandResource->header.transformResourceIdCount);
    return source + sourceBytes;
}
