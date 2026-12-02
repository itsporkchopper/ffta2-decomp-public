#include "types.h"

typedef struct EfxMapEntryView {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    s8 state;
    u8 pad[3];
} EfxMapEntryView;

extern EfxMapEntryView gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
u32 EfxMap_FindSharedResourceGroup(u32 resourceId, EfxMapEntryView *excludedEntry)
{
    s32 handleEntryIndex = 0;
    EfxMapEntryView *entry;

    goto cond;
body:
    entry = &gEfxMapHandleEntries[handleEntryIndex];
    if (entry->handle == 0) {
        goto fail;
    }
    if (entry != excludedEntry && entry->resourceId == resourceId) {
        switch (entry->state) {
        case 5:
        case 6:
            return entry->resourceGroup;
        }
    }
    handleEntryIndex++;
cond:
    if (handleEntryIndex < 8) goto body;
fail:
    return 0;
}
