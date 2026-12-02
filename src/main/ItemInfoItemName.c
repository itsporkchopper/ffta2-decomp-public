#include "types.h"

s32 gItemInfoItemNameObjectId = -1;
s32 gItemInfoItemNameCleanupObjectId = -1;

extern void Obj_DestroyById(void *objectIdInOut);
extern void ItemInfo_ClearItemIcon(s32 iconSlot, s32 bgIndex);

void ItemInfo_ClearItemName(void)
{
    Obj_DestroyById(&gItemInfoItemNameObjectId);
    Obj_DestroyById(&gItemInfoItemNameCleanupObjectId);
    ItemInfo_ClearItemIcon(6, 1);
}

extern struct { u8 f0, f1; u8 pad_a[2]; u16 itemId; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } gItemInfoState;
extern struct { u8 pad[0x9c]; s16 itemNameX; s16 itemNameY; } gItemInfoViewLayoutPrefix;
extern void MenuText_UpdateCachedMessage(void *textObjectId, u32 messageId, s32 textX, s32 textY, s32 bgIndex, s32 cachedMessageId, s32 fontPaletteIndex);
extern void ItemInfo_UpdateItemIcon(s32 iconSlot, s32 itemId, s32 bgIndex);

void ItemInfo_UpdateItemName(void)
{
    if (gItemInfoState.itemId == 0) {
        ItemInfo_ClearItemName();
        return;
    }
    MenuText_UpdateCachedMessage(&gItemInfoItemNameObjectId, (u16)(gItemInfoState.itemId + 0x2af8), gItemInfoViewLayoutPrefix.itemNameX, gItemInfoViewLayoutPrefix.itemNameY, 1, 0, 0);
    ItemInfo_UpdateItemIcon(6, gItemInfoState.itemId, 1);
}
