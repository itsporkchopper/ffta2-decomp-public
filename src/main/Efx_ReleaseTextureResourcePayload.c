#include "types.h"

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

void Efx_ReleaseTextureResourcePayload(EfxTexturePayloadReleaseView *textureResource) {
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
