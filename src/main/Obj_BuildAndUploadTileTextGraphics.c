#pragma opt_rotateloops off
#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern void *Mem_AllocByCategory(s32 allocationByteCount, s32 allocationCategory);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern s32 Text_GetGlyphTable(void);
extern void Text_CopyEncodedGlyphToTiles(u32 encodedGlyph, u8 *destination, s32 glyphTable, u32 paletteGroupIndex);
extern s32 Text_IsControlCode(u32 encodedByte);
extern u32 Text_GetControlArgument(u8 *controlToken);
extern u32 Text_GetControlCode(u32 encodedByte);
extern s32 EventMessage_GetTokenAdvance(u8 *token, s32 v);
extern void Text_QueueFontPaletteEntryUpload(s32 fontPaletteEntryIndex);
extern u32 SubBgChar_AllocTiles(s32 bgIndex, s32 tileCount);
extern void TransferQueue_PushAndFree(s32 transferKind, s32 destinationByteOffset, void *sourceBuffer, s32 byteCount);
extern void TransferQueue_Push(s32 transferKind, s32 destinationByteOffset, void *sourceBuffer, s32 byteCount);
typedef struct { u8 encodedByteCount; u8 pad[3]; u32 paletteGroupWords[1]; } TileTextEncodedLinePrefixView;
typedef struct { u8 tmp[9]; u8 dst[0x80]; u8 src[0x80]; } B;
void Obj_BuildAndUploadTileTextGraphics(u8 *tileTextObject, u8 glyphAdvanceReduction, u8 p2, u8 *encodedLine, u8 *suppliedTileGraphics)
{
    signed long r4;
    signed long glyphScanlineByteOffset;
    u8 *rasterRowDestination;
    s32 r5;
    s32 r6;
    u8 *rasterBuffer;
    s32 rasterByteOffset;
    s32 rowByteIndex;
    s32 rasterRowByteCount;
    u8 *graphicsAllocation;
    s32 glyphXOffsetPixels;
    s32 glyphTable;
    TileTextEncodedLinePrefixView *encodedLineAttributes;
    s32 screenTransferKind;
    s32 characterTransferKind;
    s32 upperGlyphRowByteOffset;
    s32 lowerGlyphRowByteOffset;
    s32 verticalRasterByteOffset;
    u8 shiftedGlyphRowBytes[9];
    u8 tiledGlyphPixels[0x80];
    u8 scanlineGlyphPixels[0x80];
    rasterRowByteCount = tileTextObject[0x370] << 2;
    *(s32 *)(tileTextObject + 0x38c) = rasterRowByteCount * (tileTextObject[0x371] << 3);
    if (suppliedTileGraphics == 0) {
        graphicsAllocation = Mem_AllocByCategory(*(s32 *)(tileTextObject + 0x38c) * 2, 0);
        *(u8 **)(tileTextObject + 0x390) = graphicsAllocation;
        MI_CpuFill8(graphicsAllocation, 0, *(s32 *)(tileTextObject + 0x38c));
        rasterBuffer = (u8 *)((u32)graphicsAllocation + (u32)*(s32 *)(tileTextObject + 0x38c));
        MI_CpuFill8(rasterBuffer, 0, *(s32 *)(tileTextObject + 0x38c));
        glyphTable = Text_GetGlyphTable();
        r6 = *(s16 *)(tileTextObject + 0x12) & 7;
        if (r6 < 4) verticalRasterByteOffset = r6 * rasterRowByteCount;
        else verticalRasterByteOffset = (r6 - 8) * rasterRowByteCount;
        encodedLineAttributes = (TileTextEncodedLinePrefixView *)(tileTextObject + 0x274);
        glyphXOffsetPixels = *(s16 *)(tileTextObject + 0x10) & 7;
        r5 = 0;
        goto cond;
body:
        if (Text_IsControlCode(encodedLine[r5]) == 0) goto plain;
        r4 = Text_GetControlArgument(encodedLine + r5);
        switch (Text_GetControlCode(encodedLine[r5])) {
        default:
            r5++;
            break;
        case 12:
            glyphXOffsetPixels -= (u32)r4;
            r5++;
            break;
        case 13:
            glyphXOffsetPixels += (u32)r4;
            r5++;
            break;
        case 15:
            if (r4 == 0) glyphXOffsetPixels += 6u;
            r5++;
            break;
        }
        goto next;
plain:
        Text_CopyEncodedGlyphToTiles(encodedLine[r5], tiledGlyphPixels, glyphTable, ((u32 *)((u8 *)encodedLineAttributes + 4))[r5] & 0xff);
        r6 = 0;
        goto c1;
b1:
        glyphScanlineByteOffset = r6 << 3;
        if (r6 < 8) {
            upperGlyphRowByteOffset = r6 << 2;
            MI_CpuCopy8(&tiledGlyphPixels[upperGlyphRowByteOffset], &scanlineGlyphPixels[glyphScanlineByteOffset], 4);
            MI_CpuCopy8(&tiledGlyphPixels[upperGlyphRowByteOffset + 0x20], &scanlineGlyphPixels[glyphScanlineByteOffset + 4], 4);
        } else {
            lowerGlyphRowByteOffset = (r6 - 8) << 2;
            MI_CpuCopy8(&tiledGlyphPixels[lowerGlyphRowByteOffset + 0x40], &scanlineGlyphPixels[glyphScanlineByteOffset], 4);
            MI_CpuCopy8(&tiledGlyphPixels[lowerGlyphRowByteOffset + 0x60], &scanlineGlyphPixels[glyphScanlineByteOffset + 4], 4);
        }
        r6++;
c1:
        if (r6 < 16) goto b1;
        r6 = 0;
        goto c2;
b2:
        rasterByteOffset = verticalRasterByteOffset + r6 * rasterRowByteCount + (glyphXOffsetPixels >> 1);
        if (rasterByteOffset < 0) {
            rasterByteOffset = 0;
        } else if ((u32)rasterByteOffset >= *(u32 *)(tileTextObject + 0x38c)) {
            goto done;
        }
        if ((glyphXOffsetPixels & 1) == 0) {
            rowByteIndex = 0;
            rasterRowDestination = rasterBuffer + rasterByteOffset;
            goto c3;
b3:
            {
                u8 alignedGlyphPixelByte = scanlineGlyphPixels[(u32)(rowByteIndex + r6 * 8)];
                u8 alignedDestinationPixelByte = rasterRowDestination[rowByteIndex];
                if ((u32)(rasterByteOffset + rowByteIndex) >= *(u32 *)(tileTextObject + 0x38c)) goto n2;
                if ((alignedGlyphPixelByte & 3) && !(alignedDestinationPixelByte & 0xf)) alignedDestinationPixelByte = (u8)(alignedDestinationPixelByte & 0xf0) | (alignedGlyphPixelByte & 0xf);
                if ((alignedGlyphPixelByte & 0x30) && !(alignedDestinationPixelByte & 0xf0)) alignedDestinationPixelByte = (u8)((alignedDestinationPixelByte & 0xf) | (alignedGlyphPixelByte & 0xf0));
                rasterRowDestination[rowByteIndex] = alignedDestinationPixelByte;
                rowByteIndex++;
            }
c3:
            if (!(rowByteIndex < 8)) goto n2; goto b3;
        } else {
            MI_CpuFill8(shiftedGlyphRowBytes, 0, 9);
            rasterRowDestination = rasterBuffer + rasterByteOffset;
            shiftedGlyphRowBytes[0] = rasterBuffer[rasterByteOffset] & 0xf;
            rowByteIndex = 0;
            goto c4;
b4:
            {
                u8 unshiftedGlyphPixelByte = scanlineGlyphPixels[(u32)(rowByteIndex + r6 * 8)];
                shiftedGlyphRowBytes[rowByteIndex] = shiftedGlyphRowBytes[rowByteIndex] | (u8)((unshiftedGlyphPixelByte & 0xf) << 4);
                rowByteIndex++;
                shiftedGlyphRowBytes[rowByteIndex] = (s32)(unshiftedGlyphPixelByte & 0xf0) >> 4;
            }
c4:
            if (rowByteIndex < 8) goto b4;
            rowByteIndex = 0;
            goto c5;
b5:
            {
                u8 shiftedGlyphPixelByte = shiftedGlyphRowBytes[rowByteIndex];
                u8 shiftedDestinationPixelByte = rasterRowDestination[rowByteIndex];
                if ((u32)(rasterByteOffset + rowByteIndex) >= *(u32 *)(tileTextObject + 0x38c)) goto n2;
                if ((shiftedGlyphPixelByte & 3) && !(shiftedDestinationPixelByte & 0xf)) shiftedDestinationPixelByte = (u8)(shiftedDestinationPixelByte & 0xf0) | (shiftedGlyphPixelByte & 0xf);
                if ((shiftedGlyphPixelByte & 0x30) && !(shiftedDestinationPixelByte & 0xf0)) shiftedDestinationPixelByte = (u8)((shiftedDestinationPixelByte & 0xf) | (shiftedGlyphPixelByte & 0xf0));
                rasterRowDestination[rowByteIndex] = shiftedDestinationPixelByte;
                rowByteIndex++;
            }
c5:
            if (rowByteIndex < 9) goto b5;
        }
n2:
        r6++;
c2:
        if (r6 < 16) goto b2;
done:
        glyphXOffsetPixels += (u32)EventMessage_GetTokenAdvance(encodedLine + r5, 0) - (u32)glyphAdvanceReduction;
next:
        r5++;
cond:
        if (r5 < encodedLineAttributes->encodedByteCount) goto body;
        r4 = 0;
        goto c6;
b6:
        r5 = 0;
        goto c7;
b7:
        r6 = 0;
        goto c8;
b8:
        *(u32 *)(graphicsAllocation + (((tileTextObject[0x370] * r4 + r5) << 5) + (r6 << 2))) =
            *(u32 *)(rasterBuffer + (r6 * rasterRowByteCount + ((r5 << 2) + ((r4 * rasterRowByteCount) << 3))));
        r6++;
c8:
        if (r6 < 8) goto b8;
        r5++;
c7:
        if (r5 < tileTextObject[0x370]) goto b7;
        r4++;
c6:
        if (r4 < tileTextObject[0x371]) goto b6;
    }
    Text_QueueFontPaletteEntryUpload(*(s32 *)(tileTextObject + 0x384));
    switch (*(u32 *)(tileTextObject + 0x388)) {
    case 0: screenTransferKind = 0x18; break;
    case 1: screenTransferKind = 0x19; break;
    case 2: screenTransferKind = 0x1a; break;
    case 3: screenTransferKind = 0x1b; break;
    }
    r4 = 0;
    goto c9;
b9:
    {
        u16 *tilemapRowBuffer = Mem_AllocByCategory(0xf8, 0);
        tilemapRowBuffer[0] = SubBgChar_AllocTiles(*(s32 *)(tileTextObject + 0x388), tileTextObject[0x370]);
        *(u16 *)(tileTextObject + r4 * 2 + 0x37c) = tilemapRowBuffer[0];
        tilemapRowBuffer[0] = tilemapRowBuffer[0] | ((u32)(*(s32 *)(tileTextObject + 0x384) >> 2) << 12);
        r5 = 1;
        goto c10;
b10:
        tilemapRowBuffer[r5] = tilemapRowBuffer[r5 - 1] + 1;
        r5++;
c10:
        if (r5 < tileTextObject[0x370]) goto b10;
        TransferQueue_PushAndFree(screenTransferKind, *(s32 *)(tileTextObject + r4 * 4 + 0x374), tilemapRowBuffer, tileTextObject[0x370] << 1);
        r4++;
    }
c9:
    if (r4 < tileTextObject[0x371]) goto b9;
    switch (*(u32 *)(tileTextObject + 0x388)) {
    case 0: characterTransferKind = 0x14; break;
    case 1: characterTransferKind = 0x15; break;
    case 2: characterTransferKind = 0x16; break;
    case 3: characterTransferKind = 0x17; break;
    }
    if (suppliedTileGraphics != 0) {
        r4 = 0;
        goto c11;
b11:
        {
            s32 rowTileCount = tileTextObject[0x370];
            TransferQueue_Push(characterTransferKind, *(u16 *)(tileTextObject + r4 * 2 + 0x37c) << 5, suppliedTileGraphics + ((r4 * rowTileCount) << 5), rowTileCount << 5);
            r4++;
        }
c11:
        if (r4 < tileTextObject[0x371]) goto b11;
        *(u8 **)(tileTextObject + 0x380) = (u8 *)((u32)suppliedTileGraphics + (((tileTextObject[0x371] - 1u) * tileTextObject[0x370]) << 5));
        return;
    }
    TransferQueue_PushAndFree(characterTransferKind, *(u16 *)(tileTextObject + 0x37c) << 5, graphicsAllocation, tileTextObject[0x370] << 5);
    r4 = 1;
    goto c12;
b12:
    {
        s32 rowTileCount = tileTextObject[0x370];
        TransferQueue_Push(characterTransferKind, *(u16 *)(tileTextObject + r4 * 2 + 0x37c) << 5, graphicsAllocation + ((r4 * rowTileCount) << 5), rowTileCount << 5);
        r4++;
    }
c12:
    if (r4 < tileTextObject[0x371]) goto b12;
    *(u8 **)(tileTextObject + 0x380) = (u8 *)((u32)graphicsAllocation + (((tileTextObject[0x371] - 1u) * tileTextObject[0x370]) << 5));
}
