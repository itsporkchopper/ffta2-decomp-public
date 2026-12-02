#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 handle;
    s32 pad;
    s32 instanceAddress;
    s32 pad2;
} EfxCommonHandleEntryView;

extern struct {
    EfxCommonHandleEntryView handleEntries[32];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;
extern EfxCommonHandleEntryView gEfxCommonLastHandleEntryStorage;
extern void Efx_ReleaseInstance(s32);

EfxCommonHandleEntryView *EfxCommon_AcquireHandleEntry(u32 unused)
{
    s32 entryIndex;
    s32 compactionIndex;
    s32 destinationIndex;

    entryIndex = 0;
    goto cond;
body:
    if (gEfxCommonFirstHandleKey.handleEntries[entryIndex].handle == 0) {
        goto done;
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
done:
    if (entryIndex != 32) {
        return &gEfxCommonFirstHandleKey.handleEntries[entryIndex];
    }
    Efx_ReleaseInstance(gEfxCommonFirstHandleKey.handleEntries[0].instanceAddress);
    compactionIndex = 0;
    goto cond2;
body2:
    destinationIndex = compactionIndex++;
    gEfxCommonFirstHandleKey.handleEntries[destinationIndex] = gEfxCommonFirstHandleKey.handleEntries[compactionIndex];
cond2:
    if (compactionIndex < 31) goto body2;
    return &gEfxCommonLastHandleEntryStorage;
}
