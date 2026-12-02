#include "efx_resource_node.h"

u32 gEfxTextureResourceHeapId = 1;

void Efx_SetTextureResourceHeapId(u32 textureResourceHeapId) {
    gEfxTextureResourceHeapId = textureResourceHeapId;
}

void Efx_ResetTextureResourceHeapSelection(void) {
    gEfxTextureResourceHeapId = 1;
}

typedef struct EfxTextureDescriptorInitializationView {
    u32 nextResourceAddress, previousResourceAddress, f8;
    s16 resourceKeyId; s8 resourceKind; s8 resourceId;
    u8 pad[0xa3 - 0x10];
    u8 fl;
    u8 pad2[0xb0 - 0xa4];
    u32 textureDataAddress, paletteDataAddress, textureByteOffset, paletteByteOffset;
} EfxTextureDescriptorInitializationView;
extern void Efx_ReleaseTextureResourcePayload(void *);

void Efx_InitializeTextureResourceDescriptor(EfxTextureDescriptorInitializationView *textureResource, EfxResourceKey *resourceKey) {
    textureResource->nextResourceAddress = 0;
    textureResource->previousResourceAddress = 0;
    textureResource->f8 = 0;
    textureResource->resourceKeyId = resourceKey->resourceKeyId;
    textureResource->resourceKind = resourceKey->resourceKind;
    textureResource->resourceId = resourceKey->resourceId;
    textureResource->textureDataAddress = 0;
    textureResource->textureByteOffset = -1;
    textureResource->paletteDataAddress = 0;
    textureResource->paletteByteOffset = -1;
    textureResource->fl &= ~1;
    Efx_ReleaseTextureResourcePayload(textureResource);
}

void Efx_ReleaseTextureResourcePayloadThunk(void *textureResource) {
    Efx_ReleaseTextureResourcePayload(textureResource);
}

typedef struct {
    u8 pad0[0x18];
    u32 f18, f1c;
    u8 pad1[0xa0 - 0x20];
    u8 payloadFormatCode, a1, paletteSizeCode;
    u8 borrowsPayloadData : 1;
    u16 textureWidth, textureHeight, a8, aa;
    u8 pad2[4];
    u32 textureDataAddress, paletteDataAddress, textureByteOffset, paletteByteOffset;
    u8 textureWidthExponent, textureHeightExponent;
} EfxTexturePayloadReleaseView;

extern void Mem_FreeAny(u32);
extern s32 Heap_FreeById(s32, void *);

void Efx_ReleaseTextureResourcePayload(void *resource) {
    EfxTexturePayloadReleaseView *textureResource = resource;
    if (textureResource->borrowsPayloadData == 0) {
        if (textureResource->textureDataAddress != 0) Mem_FreeAny(textureResource->textureDataAddress);
        if (textureResource->paletteDataAddress != 0) Mem_FreeAny(textureResource->paletteDataAddress);
        if (textureResource->textureByteOffset != -1) {
            if (Heap_FreeById(1, &textureResource->textureByteOffset) == 0) {
                if (Heap_FreeById(2, &textureResource->textureByteOffset) == 0) {
                    Heap_FreeById(0, &textureResource->textureByteOffset);
                }
            }
        }
        if (textureResource->paletteByteOffset != -1) {
            Heap_FreeById(3, &textureResource->paletteByteOffset);
        }
    }
    textureResource->payloadFormatCode = 0;
    textureResource->a1 = 0;
    textureResource->paletteSizeCode = 0;
    textureResource->textureWidth = 0;
    textureResource->textureHeight = 0;
    textureResource->a8 = 0;
    textureResource->aa = 0;
    textureResource->textureDataAddress = 0;
    textureResource->paletteDataAddress = 0;
    textureResource->f18 = 0;
    textureResource->f1c = 0;
    textureResource->borrowsPayloadData = 0;
    textureResource->textureWidthExponent = 0;
    textureResource->textureHeightExponent = 0;
}

#pragma push
typedef struct {
    u8 pad0[0xa0];
    u8 payloadFormatCode, a1, paletteSizeCode, a3;
    u16 textureWidth, textureHeight, a8, aa;
    u8 pad2[4];
    u32 textureDataAddress, paletteDataAddress, textureByteOffset, paletteByteOffset;
    u8 textureWidthExponent, textureHeightExponent;
} EfxTexturePayloadUploadView;

extern s32 FX_ModS32(s32, s32);
extern s32 Heap_AllocById(s32, s32);
extern void GraphicsTransfer_QueuePaletteBuffer(u32, s32, s32, s32);
extern void GraphicsTransfer_QueueBuffer(u32, u32, s32, s32);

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
#pragma pop
