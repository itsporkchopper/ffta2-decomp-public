#include "types.h"

typedef struct {
    u8 pad0[0xa0];
    u8 payloadFormatCode, a1, paletteSizeCode, a3;
    u16 textureWidth, textureHeight, a8, aa;
    u8 pad2[4];
    u32 textureDataAddress, paletteDataAddress, textureByteOffset, paletteByteOffset;
    u8 textureWidthExponent, textureHeightExponent;
} EfxTexturePayloadUploadView;

extern u32 gEfxTextureResourceHeapId;
extern s32 FX_ModS32(s32, s32);
extern s32 Heap_AllocById(s32, s32);
extern void GraphicsTransfer_QueuePaletteBuffer(u32, s32, s32, s32);
extern void GraphicsTransfer_QueueBuffer(u32, u32, s32, s32);
extern u8 Efx_GetTextureDimensionExponent(u16);

#pragma opt_strength_reduction off
s32 Efx_QueueTextureResourceUploads(EfxTexturePayloadUploadView *textureResource) {
    u32 paletteTransferByteCount;
    u32 textureTransferByteCount;
    s32 allocatedByteOffset;
    s32 textureChunkIndex;
    if (textureResource->textureDataAddress == 0) return 0;
    paletteTransferByteCount = textureResource->paletteSizeCode << 1;
    if (FX_ModS32(paletteTransferByteCount, 4) != 0) {
        paletteTransferByteCount += 4 - FX_ModS32(paletteTransferByteCount, 4);
    }
    textureResource->paletteByteOffset = Heap_AllocById(3, paletteTransferByteCount);
    allocatedByteOffset = textureResource->paletteByteOffset;
    if (allocatedByteOffset == -1) return 0;
    GraphicsTransfer_QueuePaletteBuffer(textureResource->paletteDataAddress, allocatedByteOffset, paletteTransferByteCount, 1);
    textureResource->paletteDataAddress = 0;
    if (textureResource->payloadFormatCode != 8) {
        textureTransferByteCount = textureResource->textureWidth * textureResource->textureHeight;
        textureResource->textureByteOffset = Heap_AllocById(gEfxTextureResourceHeapId, textureTransferByteCount);
        allocatedByteOffset = textureResource->textureByteOffset;
        if (allocatedByteOffset == -1) return 0;
        if (textureTransferByteCount >= 0x4000) {
            textureChunkIndex = 1;
            goto cond;
        body:
            GraphicsTransfer_QueueBuffer(textureResource->textureDataAddress + (textureChunkIndex << 12), textureResource->textureByteOffset + (textureChunkIndex << 12), 0x1000, 0);
            textureChunkIndex++;
        cond:
            if (textureChunkIndex < (s32)(textureTransferByteCount >> 12)) goto body;
            GraphicsTransfer_QueueBuffer(textureResource->textureDataAddress, textureResource->textureByteOffset, 0x1000, 1);
        } else {
            GraphicsTransfer_QueueBuffer(textureResource->textureDataAddress, allocatedByteOffset, textureTransferByteCount, 1);
        }
        textureResource->textureDataAddress = 0;
    }
    textureResource->textureWidthExponent = Efx_GetTextureDimensionExponent(textureResource->textureWidth);
    textureResource->textureHeightExponent = Efx_GetTextureDimensionExponent(textureResource->textureHeight);
    return 1;
}
