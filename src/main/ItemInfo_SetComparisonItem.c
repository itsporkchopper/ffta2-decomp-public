#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 itemId; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } gItemInfoState;
extern struct { u32 detailView; u32 pad; u32 f8; } gItemInfoDetailPanel;
extern u32 gItemInfoStatComparison;
extern void ItemInfo_RequestRefresh();

void ItemInfo_SetComparisonItem(u16 itemId)
{
    if (gItemInfoState.itemId != itemId) {
        ItemInfo_RequestRefresh();
    }
    gItemInfoState.itemId = itemId;
    if (gItemInfoStatComparison == 0 && gItemInfoDetailPanel.detailView == 2) {
        gItemInfoStatComparison = 2;
        ItemInfo_RequestRefresh();
    }
}
