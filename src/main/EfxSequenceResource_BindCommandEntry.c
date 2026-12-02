#include "efx_resource_relocation_scratch.h"
#include "efx_sequence_resource.h"

extern void MI_CpuCopy8(void *, void *, s32);

u8 *EfxSequenceResource_BindCommandEntry(u8 *source, s32 sourceBytes)
{
    s32 entryIndex = source[2];
    u8 *entry;
    EfxCommandResource *commandResource = EfxSequenceResource_GetOrCreateCommand(source[0], source[1]);
    if (commandResource == 0) return 0;
    entry = source + 4;
    MI_CpuCopy8(source + 0x10, entry, sourceBytes - 0xc);
    commandResource->entries[entryIndex] = (EfxCommandEntryPrefix *)entry;
    EfxCommand_GetEntryBodyByKind((EfxCommandEntryPrefix *)entry,
        (u32)entry + gEfxResourceRelocationBaseScratch.relocationBase + 0xc);
    return source + sourceBytes;
}
