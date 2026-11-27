#include "types.h"
typedef struct { u8 p[0xb8]; u32 textureByteOffset, paletteByteOffset; u8 textureWidthExponent, textureHeightExponent; u8 pc2[2]; u32 textureFormat; } EfxSpriteFrameTextureResourceView;
typedef struct { u8 p[0x18]; EfxSpriteFrameTextureResourceView **textureResources; } EfxSpriteFrameTextureTablePrefixView;
typedef struct { u32 textureByteOffset, paletteByteOffset; u8 textureFormat, textureWidthExponent, textureHeightExponent; } EfxSpriteFrameTextureInfoView;
void Efx_GetSpriteFrameTextureInfo(EfxSpriteFrameTextureTablePrefixView *spriteResource, u8 *frameRecord, EfxSpriteFrameTextureInfoView *textureInfoOut) {
    EfxSpriteFrameTextureResourceView *textureResource = spriteResource->textureResources[frameRecord[0x6d]];
    textureInfoOut->textureByteOffset = textureResource->textureByteOffset;
    textureInfoOut->paletteByteOffset = textureResource->paletteByteOffset;
    textureInfoOut->textureFormat = textureResource->textureFormat;
    textureInfoOut->textureWidthExponent = textureResource->textureWidthExponent;
    textureInfoOut->textureHeightExponent = textureResource->textureHeightExponent;
}
