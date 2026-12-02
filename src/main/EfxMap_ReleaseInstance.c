#include "efx_resource_group.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    EfxResourceGroup *resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    u32 g;
} EfxMapEntryView;
SYSTEM_DATA_ASSERT_SIZE(EfxMapEntryView, 0x1c);

extern EfxMapEntryView gEfxMapHandleEntries[8];
extern s32 EfxMap_FindSharedResourceGroup(u32, EfxMapEntryView *);
extern void Efx_ReleaseInstance(u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void EfxMap_ReleaseInstance(u32 key)
{
    s32 i = 0;
    EfxMapEntryView *entries = gEfxMapHandleEntries;
    EfxMapEntryView *entry;
    s32 j;
    goto cond;
body:
    entry = &entries[i];
    if (entry->handle == 0) {
        return;
    }
    if (entry->instance == key) {
        if (EfxMap_FindSharedResourceGroup(entry->resourceId, entry) == 0) {
            Efx_ReleaseResourceGroup(entry->resourceGroup);
        } else {
            Efx_ReleaseInstance(entry->instance);
        }
        goto cond2;
    body2:
        j = i;
        i++;
        entry = &gEfxMapHandleEntries[i];
        entries = &gEfxMapHandleEntries[j];
        *entries = *entry;
        if (gEfxMapHandleEntries[j].handle == 0) goto done;
    cond2:
        if (i < 7) goto body2;
    done:
        gEfxMapHandleEntries[7].handle = 0;
        return;
    }
    i++;
cond:
    if (i < 8) goto body;
}
