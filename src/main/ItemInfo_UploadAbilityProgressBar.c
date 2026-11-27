#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x1c]; u8 *textureOffset; } SpriteTextureDestinationAccess;
extern SpriteTextureDestinationAccess gItemInfoSpriteLoad;
extern u8 gItemInfoAbilityProgressBarTemplate[];
extern void *Mem_AllocByCategory(u32 allocationByteCount, u32 allocationCategory);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void TransferQueue_PushAndFree(u32 transferKind, u8 *destination, void *sourceBuffer, u32 byteCount);
extern void TransferQueue_Push(u32 transferKind, u8 *destination, void *sourceBuffer, u32 byteCount);

void ItemInfo_UploadAbilityProgressBar(u32 barSlot, u32 progressValue, u32 progressLimit)
{
    s32 oddColumnFlag;
    s32 i;
    u8 *progressBuffer;
    u32 textureByteOffset;
    s32 missingColumnCount;
    u32 start;
    s32 wholeClearBytes;
    u32 wholeTilesToClear;
    u32 partialTileColumns;
    u8 *clearBuffer;
    u32 tileRowBits;

    switch (barSlot) {
    case 0: textureByteOffset = 0x2d00; break;
    case 1: textureByteOffset = 0x3100; break;
    case 2: textureByteOffset = 0x3400; break;
    case 3: textureByteOffset = 0x3780; break;
    case 4: textureByteOffset = 0x3880; break;
    case 5: textureByteOffset = 0x3980; break;
    case 6: textureByteOffset = 0x3a80; break;
    case 7: textureByteOffset = 0x3b80; break;
    default: return;
    }
    if (progressLimit == 0) {
        clearBuffer = Mem_AllocByCategory(0x100, 0);
        MI_CpuFill8(clearBuffer, 0, 0x100);
        TransferQueue_PushAndFree(0x23, gItemInfoSpriteLoad.textureOffset + textureByteOffset, clearBuffer, 0x100);
        return;
    }
    if (progressValue >= progressLimit) {
        TransferQueue_Push(0x23, gItemInfoSpriteLoad.textureOffset + textureByteOffset, gItemInfoAbilityProgressBarTemplate, 0x100);
        return;
    }
    missingColumnCount = (s32)((progressLimit - progressValue) * 0x3e) / (s32)progressLimit + 1;
    progressBuffer = Mem_AllocByCategory(0x100, 0);
    wholeTilesToClear = (u32)missingColumnCount >> 3;
    start = 7 - wholeTilesToClear;
    partialTileColumns = missingColumnCount & 7;
    if (partialTileColumns == 0) start++;
    MI_CpuCopy8(gItemInfoAbilityProgressBarTemplate, progressBuffer, 0x100);
    i = start + 1;
    goto c1;
b1:
    MI_CpuFill8(progressBuffer + i * 0x20, 0, 0x20);
    i++;
c1:
    if (i < 8) goto b1;
    if (wholeTilesToClear + start == 8) {
        MI_CpuFill8(progressBuffer + start * 0x20, 0, 0x20);
    } else {
        i = 0;
        wholeClearBytes = partialTileColumns >> 1;
        start = (u32)(progressBuffer + start * 0x20);
        goto c2;
b2:
        oddColumnFlag = missingColumnCount & 1;
        {
            tileRowBits = ((u32 *)start)[i];
            if (oddColumnFlag == 0) {
                switch (wholeClearBytes) {
                case 1: tileRowBits &= 0x00ffffff; break;
                case 2: tileRowBits &= 0xffff; break;
                case 3: tileRowBits &= 0xff; break;
                case 4: tileRowBits = 0; break;
                }
            } else {
                switch (wholeClearBytes) {
                case 0: tileRowBits &= 0x0fffffff; break;
                case 1: tileRowBits &= 0xfffff; break;
                case 2: tileRowBits &= 0xfff; break;
                case 3: tileRowBits &= 0xf; break;
                }
            }
            ((u32 *)start)[i] = tileRowBits;
            i++;
        }
c2:
        if (i < 8) goto b2;
    }
    TransferQueue_PushAndFree(0x23, gItemInfoSpriteLoad.textureOffset + textureByteOffset, progressBuffer, 0x100);
}
