#include "efx_resource_relocation_scratch.h"
#include "efx_sequence_resource.h"

extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_CopyCommandEntry(s8 *source, s32 sourceBytes)
{
    EfxCommandEntryPrefix *entry = EfxSequenceResource_AllocateCommandEntry((u8)source[0], (u8)source[1],
        (u8)source[2], source[3], sourceBytes - 0xc);
    if (entry == 0) return 0;
    MI_CpuCopy8(source + 0x10, entry, sourceBytes - 0xc);
    EfxCommand_GetEntryBodyByKind(entry, (u32)entry + gEfxResourceRelocationBaseScratch.relocationBase);
    return (u8 *)source + sourceBytes;
}
