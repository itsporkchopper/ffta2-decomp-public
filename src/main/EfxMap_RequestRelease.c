#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    u32 f18;
} EfxMapEntryView;

extern EfxMapEntryView gEfxMapHandleEntries[8];
extern s32 EfxMap_TryReleaseEntry(EfxMapEntryView *);

#pragma opt_strength_reduction off
s32 EfxMap_RequestRelease(u32 handle)
{
    s32 handleEntryIndex;
    s32 destinationIndex;
    EfxMapEntryView *entry;
    EfxMapEntryView *d;

    if (handle == 0) return 0;
    handleEntryIndex = 0;
    goto c;
b:
    entry = &gEfxMapHandleEntries[handleEntryIndex];
    if (entry->handle == 0) return 0;
    if (entry->handle == handle) goto e;
    handleEntryIndex++;
c:
    if (handleEntryIndex < 8) goto b;
e:
    if (handleEntryIndex == 8) return 0;
    if (EfxMap_TryReleaseEntry(entry) == 1) {
        goto c2;
    b2:
        destinationIndex = handleEntryIndex++;
        gEfxMapHandleEntries[destinationIndex] = gEfxMapHandleEntries[handleEntryIndex];
    c2:
        if (handleEntryIndex < 7) goto b2;
        gEfxMapHandleEntries[7].handle = 0;
    }
    return 1;
}
