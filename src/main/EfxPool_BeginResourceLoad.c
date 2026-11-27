#include "types.h"

typedef struct EfxPoolResourceLoadEntryView {
    u32 handle;
    u32 resourceGroupAddress;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u16 resourceId;
    u8 entryState : 4;
    u8 b16h : 4;
    u8 b17;
    u32 nextEntryAddress;
    u32 previousEntryAddress;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 resourceKind;
} EfxPoolResourceLoadEntryView;

extern struct {
    u8 pad[0x290];
    u8 resourceLoadActive;
} gEfxPoolEntryAndLoadStatePrefix;
extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Efx_AcquireLoadRequest(void);
extern s32 Efx_StartLoadRequest(u32, u32, u32, u32);

u32 EfxPool_BeginResourceLoad(EfxPoolResourceLoadEntryView *entry)
{
    if (gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive != 0) {
        entry->entryState = 1;
        return 1;
    }
    entry->resourceByteCount = Efx_GetResourceFileSize(entry->resourceKind, entry->resourceId);
    entry->loadRequestIndex = Efx_AcquireLoadRequest();
    if (Efx_StartLoadRequest(entry->resourceKind, entry->resourceId, entry->resourceByteCount, entry->loadRequestIndex) == 0) {
        entry->sequenceResourceIndex = 1;
    }
    entry->entryState = 2;
    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 1;
    return 1;
}
