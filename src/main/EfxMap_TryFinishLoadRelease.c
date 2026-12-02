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
extern s32 Efx_IsLoadRequestFree(u32);

s32 EfxMap_TryFinishLoadRelease(EfxMapEntryView *entry)
{
    if (Efx_IsLoadRequestFree(entry->loadRequest) == 0) {
        return 0;
    }
    entry->handle = 0;
    entry->state = 0;
    gEfxMapHandleEntries[0xe4] = 0;
    return 1;
}
