#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 shutdownRequested; u32 f30; u32 f34; u32 f38; u32 f3c; } gItemInfoState;
extern void ItemInfo_ReleaseViewGraphics(void);
extern void ItemInfo_ResetDetailPanel(void);
extern void ItemInfo_ClearItemName(void);
extern void ItemInfo_ReleaseItemIconTiles(void);

void ItemInfo_StopItemView(void)
{
    gItemInfoState.shutdownRequested = 1;
    ItemInfo_ReleaseViewGraphics();
    ItemInfo_ResetDetailPanel();
    ItemInfo_ClearItemName();
    ItemInfo_ReleaseItemIconTiles();
}
