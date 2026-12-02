#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    u32 g;
} EfxMapEntryView;

extern EfxMapEntryView gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
EfxMapEntryView *EfxMap_FindFreeHandleEntry(void)
{
    s32 handleEntryIndex = 0;

    goto cond;
body:
    if (gEfxMapHandleEntries[handleEntryIndex].handle == 0) {
        return &gEfxMapHandleEntries[handleEntryIndex];
    }
    handleEntryIndex++;
cond:
    if (handleEntryIndex < 8) goto body;
    return 0;
}
