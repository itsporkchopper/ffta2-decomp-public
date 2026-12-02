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
extern s32 gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_UnregisterInstance(s32 instanceAddress)
{
    s32 entryIndex;
    s32 destinationIndex;
    s32 *instanceAddressSlot;

    entryIndex = 0;
    goto cond;
body:
    if (gEfxCommonFirstHandleKey.handleEntries[entryIndex].handle == 0) {
        return;
    }
    instanceAddressSlot = gEfxCommonFirstInstanceAndFollowingEntriesStorage[entryIndex];
    if (*instanceAddressSlot == instanceAddress) {
        goto cond2;
    body2:
        destinationIndex = entryIndex++;
        gEfxCommonFirstHandleKey.handleEntries[destinationIndex] = gEfxCommonFirstHandleKey.handleEntries[entryIndex];
    cond2:
        if (entryIndex < 31) goto body2;
        gEfxCommonFirstHandleKey.handleEntries[31].handle = 0;
        return;
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
}
