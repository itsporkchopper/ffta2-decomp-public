#include "types.h"

extern u32 gEfxResourceRelocationBaseScratch;
extern u8 *EfxSequenceResource_GetOrCreateCommand(s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void EfxCommand_GetEntryBodyByKind(void *, void *);

u8 *EfxSequenceResource_BindCommandEntry(u8 *source, s32 sourceBytes)
{
    s32 entryIndex = source[2];
    u8 *entry;
    u8 *commandResource = EfxSequenceResource_GetOrCreateCommand(source[0], source[1]);
    if (commandResource == 0) return 0;
    entry = source + 4;
    MI_CpuCopy8(source + 0x10, entry, sourceBytes - 0xc);
    *(u8 **)(commandResource + entryIndex * 4 + 0x14) = entry;
    EfxCommand_GetEntryBodyByKind(entry, entry + gEfxResourceRelocationBaseScratch + 0xc);
    return source + sourceBytes;
}
