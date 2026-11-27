#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 itemId; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } gItemInfoState;
extern struct { u8 pad[0x9c]; s16 h9c; s16 h9e; } gItemInfoViewLayoutPrefix;
extern u8 gItemInfoItemNameObjectId[];
extern void ItemInfo_ClearItemName(void);
extern void MenuText_UpdateCachedMessage(void *p, u32 v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void ItemInfo_UpdateItemIcon(s32 a, s32 b, s32 c);

void ItemInfo_UpdateItemName(void)
{
    if (gItemInfoState.itemId == 0) {
        ItemInfo_ClearItemName();
        return;
    }
    MenuText_UpdateCachedMessage(gItemInfoItemNameObjectId, (u16)(gItemInfoState.itemId + 0x2af8), gItemInfoViewLayoutPrefix.h9c, gItemInfoViewLayoutPrefix.h9e, 1, 0, 0);
    ItemInfo_UpdateItemIcon(6, gItemInfoState.itemId, 1);
}
