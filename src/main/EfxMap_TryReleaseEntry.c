#include "efx_resource_group.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    EfxResourceGroup *resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    s8 state;
    u8 pad[3];
} EfxMapEntryView;
SYSTEM_DATA_ASSERT_SIZE(EfxMapEntryView, 0x1c);

extern u8 gEfxMapHandleEntries[];
extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);
extern s32 EfxMap_TryFinishLoadRelease(EfxMapEntryView *);
extern s32 EfxMap_FindSharedResourceGroup(u32, EfxMapEntryView *);
extern void Efx_ReleaseInstance(u32);

s32 EfxMap_TryReleaseEntry(EfxMapEntryView *entry)
{
    switch (entry->state) {
    case 0:
        return 0;
    case 1:
        entry->handle = 0;
        entry->state = 0;
        return 1;
    case 2:
        if (Efx_PollLoadRequest(entry->loadRequest) != 0) {
            EfxMap_TryFinishLoadRelease(entry);
            gEfxMapHandleEntries[0xe4] = 0;
            return 1;
        }
        Efx_CancelLoadRequest(entry->loadRequest);
        entry->state = 4;
        return 0;
    case 3:
        EfxMap_TryFinishLoadRelease(entry);
        gEfxMapHandleEntries[0xe4] = 0;
        return 1;
    case 4:
        return 0;
    case 5:
        if (EfxMap_FindSharedResourceGroup(entry->resourceId, entry) == 0) {
            Efx_ReleaseResourceGroup(entry->resourceGroup);
        }
        entry->handle = 0;
        entry->state = 0;
        return 1;
    case 6:
        Efx_ReleaseInstance(entry->instance);
        if (EfxMap_FindSharedResourceGroup(entry->resourceId, entry) == 0) {
            Efx_ReleaseResourceGroup(entry->resourceGroup);
            entry->instance = 0;
        }
        entry->handle = 0;
        entry->state = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}
