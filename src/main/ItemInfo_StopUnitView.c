#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 abilityProgressPointers; u32 selectedUnit; u32 abilityProgressLimits; u32 f1c; u32 f20; u32 abilityRows; u32 pad28; u32 shutdownRequested; u32 f30; u32 f34; u32 f38; } gItemInfoState;
extern void ItemInfo_ReleaseViewGraphics(void);
extern void ItemInfo_ResetDetailPanel(void);
extern void ItemInfo_ClearUnitLabels(void);
extern void Bg_ConfigureSubLayout(s32 mode);
extern void ResourceHeap_Free(s32 heapId, u32 address);
extern void ItemInfo_ReleaseItemIconTiles(void);

void ItemInfo_StopUnitView(void)
{
    u32 ownedBuffer;
    gItemInfoState.shutdownRequested = 1;
    gItemInfoState.selectedUnit = 0;
    ItemInfo_ReleaseViewGraphics();
    ItemInfo_ResetDetailPanel();
    ItemInfo_ClearUnitLabels();
    Bg_ConfigureSubLayout(0);
    ownedBuffer = gItemInfoState.abilityRows;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityRows = 0;
    }
    ownedBuffer = gItemInfoState.abilityProgressPointers;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityProgressPointers = 0;
    }
    ownedBuffer = gItemInfoState.abilityProgressLimits;
    if (ownedBuffer != 0) {
        ResourceHeap_Free(4, ownedBuffer);
        gItemInfoState.abilityProgressLimits = 0;
    }
    ItemInfo_ReleaseItemIconTiles();
}
