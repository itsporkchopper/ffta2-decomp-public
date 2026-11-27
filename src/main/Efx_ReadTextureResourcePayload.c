#include "types.h"

typedef struct {
    u8 pad0[0xa0];
    u8 payloadFormatCode, a1, paletteSizeCode;
    u8 borrowsPayloadData : 1;
    u16 textureWidth, textureHeight, a8, aa;
    u8 pad2[4];
    u32 textureDataAddress, paletteDataAddress;
    u8 pad3[0xc4 - 0xb8];
    u32 textureFormat;
} EfxTexturePayloadAccessView;

typedef struct {
    u8 pad[2];
    u8 lo : 3;
    u8 borrowTexturePayloadData : 1;
} EfxTexturePayloadBorrowFlagView;

extern EfxTexturePayloadBorrowFlagView *gEfxCurrentResourceGroup;
extern void Efx_ReleaseTextureResourcePayload(EfxTexturePayloadAccessView *);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Mem_AllocByCategory(u32, u32);
extern u32 Mem_GetLargestAllocatableSize(u32);
extern s32 Efx_QueueTextureResourceUploads(EfxTexturePayloadAccessView *);

#pragma opt_propagation off
#pragma opt_lifetimes off
u8 *Efx_ReadTextureResourcePayload(EfxTexturePayloadAccessView *textureResource, s8 *payload) {
    s8 *payloadCursor;
    u32 payloadBlockByteCount;
    s32 sourceFormatCode;
    Efx_ReleaseTextureResourcePayload(textureResource);
    sourceFormatCode = *payload;
    payloadCursor = payload + 1;
    textureResource->payloadFormatCode = sourceFormatCode;
    if ((sourceFormatCode & 0xff) == 0xff) goto end;
    textureResource->paletteSizeCode = payloadCursor[1];
    MI_CpuCopy8(payloadCursor + 3, &textureResource->textureWidth, 2);
    MI_CpuCopy8(payloadCursor + 5, &textureResource->textureHeight, 2);
    MI_CpuCopy8(payloadCursor + 7, &textureResource->a8, 2);
    MI_CpuCopy8(payloadCursor + 9, &textureResource->aa, 2);
    payloadCursor += 0xf;
    if (gEfxCurrentResourceGroup->borrowTexturePayloadData != 0) textureResource->borrowsPayloadData = 1;
    else textureResource->borrowsPayloadData = 0;
    if (textureResource->paletteSizeCode != 0) {
        switch (textureResource->payloadFormatCode) {
        case 0: case 0x80: payloadBlockByteCount = textureResource->paletteSizeCode << 6; break;
        case 1: case 0x81: payloadBlockByteCount = textureResource->paletteSizeCode << 10; break;
        case 6: case 7: case 8: payloadBlockByteCount = textureResource->paletteSizeCode << 1; break;
        default: return 0;
        }
        if (textureResource->borrowsPayloadData) {
            textureResource->paletteDataAddress = (u32)payloadCursor;
            payloadCursor += payloadBlockByteCount;
        } else {
            textureResource->paletteDataAddress = Mem_AllocByCategory(payloadBlockByteCount, 2);
            MI_CpuCopy8(payloadCursor, (void *)textureResource->paletteDataAddress, payloadBlockByteCount);
            payloadCursor += payloadBlockByteCount;
        }
    }
    switch (textureResource->payloadFormatCode) {
    case 0: payloadBlockByteCount = (s32)((u32)textureResource->textureWidth * textureResource->textureHeight) / 2; break;
    case 1: case 6: case 7: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight; break;
    case 8: payloadBlockByteCount = (s32)((u32)textureResource->textureWidth * textureResource->textureHeight) / 4; break;
    case 0x80: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight * 4; break;
    case 0x81: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight * 4; break;
    case 2: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight * 2; break;
    case 3: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight * 3; break;
    case 4: payloadBlockByteCount = (u32)textureResource->textureWidth * textureResource->textureHeight * 4; break;
    case 0xff: goto end;
    default: goto end;
    }
    if (textureResource->borrowsPayloadData) {
        textureResource->textureDataAddress = (u32)payloadCursor;
        payloadCursor += payloadBlockByteCount;
    } else {
        if (payloadBlockByteCount > Mem_GetLargestAllocatableSize(5)) textureResource->textureDataAddress = Mem_AllocByCategory(payloadBlockByteCount, 0);
        else textureResource->textureDataAddress = Mem_AllocByCategory(payloadBlockByteCount, 2);
        MI_CpuCopy8(payloadCursor, (void *)textureResource->textureDataAddress, payloadBlockByteCount);
        payloadCursor += payloadBlockByteCount;
    }
    switch (textureResource->payloadFormatCode) {
    case 6: textureResource->textureFormat = 6; break;
    case 7: textureResource->textureFormat = 1; break;
    case 8: textureResource->textureFormat = 5; break;
    default: textureResource->textureFormat = 0; break;
    }
    Efx_QueueTextureResourceUploads(textureResource);
end:
    return payloadCursor;
}
