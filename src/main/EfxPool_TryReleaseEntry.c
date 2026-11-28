#include "types.h"

typedef struct EfxPoolReleaseEntryPrefixView {
    u32 handle;
    u32 resourceGroupAddress;
    u32 instanceAddress;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u16 resourceId;
    u8 entryState : 4;
    u8 b16h : 4;
    u8 b17;
} EfxPoolReleaseEntryPrefixView;

extern struct {
    u8 pad[0x290];
    u8 resourceLoadActive;
} gEfxPoolEntryAndLoadStatePrefix;
extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);
extern void Efx_ReleaseResourceGroup(u32);

u32 EfxPool_TryReleaseEntry(EfxPoolReleaseEntryPrefixView *entry)
{
    switch (entry->entryState) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        if (Efx_PollLoadRequest(entry->loadRequestIndex) != 0) {
            Efx_CancelLoadRequest(entry->loadRequestIndex);
            gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
            return 1;
        }
        entry->entryState = 4;
        return 0;
    case 3:
        Efx_CancelLoadRequest(entry->loadRequestIndex);
        gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
        return 1;
    case 4:
        return 0;
    case 5:
    case 8:
        gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
        Efx_ReleaseResourceGroup(entry->resourceGroupAddress);
        return 1;
    case 6:
        Efx_ReleaseResourceGroup(entry->resourceGroupAddress);
        entry->instanceAddress = 0;
        entry->entryState = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}
