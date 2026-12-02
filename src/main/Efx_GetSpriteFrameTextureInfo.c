#include "efx_element_resource.h"
typedef struct { u8 p[0xb8]; u32 textureByteOffset, paletteByteOffset; u8 textureWidthExponent, textureHeightExponent; u8 pc2[2]; u32 textureFormat; } EfxSpriteFrameTextureResourceView;
typedef struct { u8 p[0x18]; EfxSpriteFrameTextureResourceView **textureResources; } EfxSpriteFrameTextureTablePrefixView;
void Efx_GetSpriteFrameTextureInfo(const void *spriteResource, const void *frameRecord, EfxComponentTextureDescriptor *textureInfoOut) {
    const EfxSpriteFrameTextureTablePrefixView *textureTable = spriteResource;
    const u8 *frameBytes = frameRecord;
    const EfxSpriteFrameTextureResourceView *textureResource = textureTable->textureResources[frameBytes[0x6d]];
    textureInfoOut->textureByteOffset = textureResource->textureByteOffset;
    textureInfoOut->paletteByteOffset = textureResource->paletteByteOffset;
    textureInfoOut->textureFormat = textureResource->textureFormat;
    textureInfoOut->textureWidthExponent = textureResource->textureWidthExponent;
    textureInfoOut->textureHeightExponent = textureResource->textureHeightExponent;
}
