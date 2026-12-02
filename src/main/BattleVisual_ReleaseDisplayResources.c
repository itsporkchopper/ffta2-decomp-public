#include "types.h"

typedef struct BattleDisplayResourceEntryView { struct BattleDisplayResourceEntryView *next; s32 previousEntryAddress, referenceCount, resourceEntryIndex, textureHeapAddress; } BattleDisplayResourceEntryView;
typedef struct { u8 pad[0x2e4]; struct { s32 a[0x100]; s32 paletteHeapAddress, entryPaletteHeapAddress; } paletteHeaps; } DisplayContextPaletteHeapsView;
typedef struct { u8 pad[0x6ac]; s32 activeDisplayHeadAddress; s32 f6b0, f6b4; BattleDisplayResourceEntryView *resourceEntryHead; s32 loadedResourceAddresses[8]; s32 f6dc; s32 textureHeapAddress; s32 f6e4; s32 f6e8; } BattleDisplayResourceReleaseStateView;

extern void BattleVisual_ReleaseActiveDisplayNode(BattleDisplayResourceReleaseStateView *displayContext, s32 activeDisplayAddress);
extern void Heap_FreeById(s32 heapId, void *allocationAddressSlot);
extern void Mem_Free(s32 allocationAddress);

void BattleVisual_ReleaseDisplayResources(BattleDisplayResourceReleaseStateView *displayContext)
{
    BattleDisplayResourceEntryView *resourceEntry;
    u32 resourceIndex;
    s32 activeDisplayAddress;

    goto c1;
b1:
    BattleVisual_ReleaseActiveDisplayNode(displayContext, activeDisplayAddress);
c1:
    activeDisplayAddress = displayContext->activeDisplayHeadAddress;
    if (activeDisplayAddress != 0) goto b1;
    resourceEntry = displayContext->resourceEntryHead;
    goto c2;
b2:
    Heap_FreeById(8, &resourceEntry->textureHeapAddress);
    resourceEntry = resourceEntry->next;
c2:
    if (resourceEntry != 0) goto b2;
    resourceIndex = 0;
    goto c3;
b3:
    Mem_Free(displayContext->loadedResourceAddresses[resourceIndex]);
    resourceIndex++;
c3:
    if (resourceIndex < 8) goto b3;
    Heap_FreeById(8, &displayContext->textureHeapAddress);
    Heap_FreeById(9, &((DisplayContextPaletteHeapsView *)displayContext)->paletteHeaps.paletteHeapAddress);
    Heap_FreeById(9, &((DisplayContextPaletteHeapsView *)displayContext)->paletteHeaps.entryPaletteHeapAddress);
}
