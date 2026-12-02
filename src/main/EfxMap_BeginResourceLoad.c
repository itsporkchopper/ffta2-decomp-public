#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    s8 state;
    u8 pad[3];
} EfxMapEntryView;

extern u8 gEfxMapHandleEntries[];
extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Efx_AcquireLoadRequest(void);
extern void Efx_StartLoadRequest(u32, u32, u32, u32);

s32 EfxMap_BeginResourceLoad(EfxMapEntryView *entry)
{
    if (gEfxMapHandleEntries[0xe4] != 0) {
        entry->state = 1;
        return 1;
    }
    entry->resourceFileSize = Efx_GetResourceFileSize(2, (u16)entry->resourceId);
    entry->loadRequest = Efx_AcquireLoadRequest();
    Efx_StartLoadRequest(2, (u16)entry->resourceId, entry->resourceFileSize, entry->loadRequest);
    entry->state = 2;
    gEfxMapHandleEntries[0xe4] = 1;
    return 1;
}
