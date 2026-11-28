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

EfxCommonHandleEntryView *EfxCommon_FindHandleEntry(s32 handle)
{
    s32 entryIndex;
    s32 entryHandle;

    entryIndex = 0;
    goto cond;
body:
    entryHandle = gEfxCommonFirstHandleKey.handleEntries[entryIndex].handle;
    if (handle == entryHandle) {
        return &gEfxCommonFirstHandleKey.handleEntries[entryIndex];
    }
    if (entryHandle == 0) {
        goto end;
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
end:
    return 0;
}
