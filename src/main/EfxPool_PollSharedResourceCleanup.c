#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x290];
    u8 b290;
} gEfxPoolEntryAndLoadStatePrefix;
extern void EfxPool_RequestSharedResourceCleanup(void);
extern s32 EfxAudio_IsArchiveReleaseFinished(void);

BOOL EfxPool_PollSharedResourceCleanup(void)
{
    if (gEfxPoolSharedMagicResourceHandle.w10 == 0) {
        return 1;
    }
    gEfxPoolSharedMagicResourceHandle.w10 = 0;
    EfxPool_RequestSharedResourceCleanup();
    if (gEfxPoolEntryAndLoadStatePrefix.b290 != 0) {
        return 0;
    }
    if (EfxAudio_IsArchiveReleaseFinished() == 0) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.w10 = 0;
    return 1;
}
