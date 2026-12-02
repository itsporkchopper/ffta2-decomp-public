#include "types.h"

extern u32 gItemInfoIconCharOffsets[];
extern u32 SubBgChar_AllocBytes(u32 heapIndex, u32 sizeBytes);

void ItemInfo_AllocateItemIconTiles(void)
{
    s32 iconSlot;
    iconSlot = 0;
    goto c;
b:
    gItemInfoIconCharOffsets[iconSlot] = SubBgChar_AllocBytes(iconSlot == 6 ? 1 : 3, 0x80);
    iconSlot++;
c:
    if (iconSlot < 7) goto b;
}

extern void SubBgChar_FreeAddress(u32 heapIndex, u32 address);

void ItemInfo_ReleaseItemIconTiles(void)
{
    s32 iconSlot;
    iconSlot = 0;
    goto c;
b:
    SubBgChar_FreeAddress(iconSlot == 6 ? 1 : 3, gItemInfoIconCharOffsets[iconSlot]);
    gItemInfoIconCharOffsets[iconSlot] = -1;
    iconSlot++;
c:
    if (iconSlot < 7) goto b;
}

extern u8 gItemInfoIconClearTransferBuffer[];
extern void SubBgChar_QueueTransfer(u32 bgIndex, void *source, u32 destination, u32 byteCount, u32 freeSource);

void ItemInfo_ClearItemIcon(u32 iconSlot, u32 bgIndex)
{
    SubBgChar_QueueTransfer(bgIndex, gItemInfoIconClearTransferBuffer, gItemInfoIconCharOffsets[iconSlot], 0x80, 0);
}

extern void ItemInfo_ClearItemIcon(u32 iconSlot, u32 bgIndex);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *iconTextureOut, u32 itemId);
extern void *Mem_AllocByCategory(u32 signedSize, u32 allocationCategory);
extern void Graphics_ConvertIndexedImageToTiles(void *destinationTiles, void *sourcePixels, u32 destinationFormat, u32 sourceFormat, u32 widthPixels, u32 heightPixels, u32 paletteGroup);
extern void SubBgChar_QueueTransfer(u32 bgIndex, void *sourceData, u32 destinationOffset, u32 byteCount, u32 releaseSource);
extern void TransferQueue_PushAndFree(u32 transferKind, u32 destinationOffset, void *sourceData, u32 byteCount);

void ItemInfo_UpdateItemIcon(u32 iconSlot, u32 itemId, u32 bgIndex)
{
    u8 iconTexture[0x80];
    u32 paletteIndex;
    void *tileData;
    u32 tilemapTransferKind;
    u32 topRowOffset;
    u32 bottomRowOffset;
    u16 *topRow;
    u16 *bottomRow;

    if (itemId == 0) {
        ItemInfo_ClearItemIcon(iconSlot, bgIndex);
        return;
    }
    paletteIndex = (u8)ItemIcon_CopyTextureAndGetPaletteIndex(iconTexture, itemId);
    tileData = Mem_AllocByCategory(0x80, 0);
    Graphics_ConvertIndexedImageToTiles(tileData, iconTexture, 0, 3, 0x10, 0x10, 0);
    SubBgChar_QueueTransfer(bgIndex, tileData, gItemInfoIconCharOffsets[iconSlot], 0x80, 1);
    switch (bgIndex) {
    case 0: tilemapTransferKind = 0x18; break;
    case 1: tilemapTransferKind = 0x19; break;
    case 2: tilemapTransferKind = 0x1a; break;
    case 3: tilemapTransferKind = 0x1b; break;
    }
    switch (iconSlot) {
    case 0: topRowOffset = 0x1e2; bottomRowOffset = topRowOffset + 0x40; break;
    case 1: topRowOffset = 0xa2; bottomRowOffset = 0xe2; break;
    case 2: topRowOffset = 0x122; bottomRowOffset = topRowOffset + 0x40; break;
    case 3: topRowOffset = 0x1a2; bottomRowOffset = topRowOffset + 0x40; break;
    case 4: topRowOffset = 0x222; bottomRowOffset = topRowOffset + 0x40; break;
    case 5: topRowOffset = 0x2a2; bottomRowOffset = topRowOffset + 0x40; break;
    case 6: topRowOffset = 0x244; bottomRowOffset = 0x284; break;
    default: topRowOffset = 0; bottomRowOffset = topRowOffset; break;
    }
    topRow = Mem_AllocByCategory(4, 0);
    bottomRow = Mem_AllocByCategory(4, 0);
    topRow[0] = (gItemInfoIconCharOffsets[iconSlot] >> 5) | ((paletteIndex + 0xd) << 12);
    topRow[1] = topRow[0] + 1;
    bottomRow[0] = topRow[0] + 2;
    bottomRow[1] = topRow[0] + 3;
    TransferQueue_PushAndFree(tilemapTransferKind, topRowOffset, topRow, 4);
    TransferQueue_PushAndFree(tilemapTransferKind, bottomRowOffset, bottomRow, 4);
}
