#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 handle;
    s32 pad;
    s32 instance;
    s32 pad2;
} EfxCommonHandleEntryView;

extern struct {
    EfxCommonHandleEntryView entries[32];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;
extern void Efx_ReleaseInstance(s32);

void EfxCommon_ReleaseHandle(s32 handle)
{
    s32 entryIndex;
    s32 destinationIndex;
    EfxCommonHandleEntryView *entry;

    entryIndex = 0;
    goto cond;
body:
    entry = &gEfxCommonFirstHandleKey.entries[entryIndex];
    if (entry->handle == 0) {
        return;
    }
    if (entry->handle == handle) {
        Efx_ReleaseInstance(entry->instance);
        goto cond2;
    body2:
        destinationIndex = entryIndex++;
        gEfxCommonFirstHandleKey.entries[destinationIndex] = gEfxCommonFirstHandleKey.entries[entryIndex];
    cond2:
        if (entryIndex < 31) goto body2;
        gEfxCommonFirstHandleKey.entries[31].handle = 0;
        return;
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
}
