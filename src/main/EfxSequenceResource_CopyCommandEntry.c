#include "types.h"

extern u32 gEfxResourceRelocationBaseScratch;
extern u8 *EfxSequenceResource_AllocateCommandEntry(s32, s32, s32, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void EfxCommand_GetEntryBodyByKind(void *, void *);

u8 *EfxSequenceResource_CopyCommandEntry(s8 *source, s32 sourceBytes)
{
    u8 *entry = EfxSequenceResource_AllocateCommandEntry((u8)source[0], (u8)source[1], (u8)source[2], source[3], sourceBytes - 0xc);
    if (entry == 0) return 0;
    MI_CpuCopy8(source + 0x10, entry, sourceBytes - 0xc);
    EfxCommand_GetEntryBodyByKind(entry, entry + gEfxResourceRelocationBaseScratch);
    return (u8 *)source + sourceBytes;
}
