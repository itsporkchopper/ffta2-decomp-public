#include "graphics_quad_material.h"

typedef struct { u8 p0[6]; u8 format; u8 p7[9]; u8 widthExponent; u8 heightExponent; u16 paletteBankByteSize; u8 p14[0x24]; s32 pixelAddress; } UiTextureCacheEntryPrefixView;
extern u8 gMapCursorTileTextureLookupNameStorage[];
extern UiTextureCacheEntryPrefixView *UiTexture_FindByName(void *);
extern u8 *UiTexture_GetPaletteAddress(UiTextureCacheEntryPrefixView *, s32);

s32 Map_ConfigureCursorTileTexture(GraphicsQuadMaterial *material)
{
    UiTextureCacheEntryPrefixView *textureEntry = UiTexture_FindByName(gMapCursorTileTextureLookupNameStorage);
    u32 paletteBankByteSize;
    s32 v;
    if (textureEntry == 0) return 0;
    v = textureEntry->format;
    material->textureFormat = v;
    material->textureCoordinateGenerationMode = 1;
    v = textureEntry->widthExponent;
    material->textureWidthCode = v;
    v = textureEntry->heightExponent;
    material->textureHeightCode = v;
    material->textureRepeatMode = 0;
    material->textureFlipMode = 0;
    material->transparentPaletteZero = 1;
    v = textureEntry->pixelAddress;
    material->textureBaseByteOffset = v;
    v = material->textureFormat;
    material->paletteAddressFormat = v;
    paletteBankByteSize = textureEntry->paletteBankByteSize;
    material->paletteBaseByteOffset = (s32)(UiTexture_GetPaletteAddress(textureEntry, 0) + paletteBankByteSize * 5);
    material->polygonMode = 0;
    material->polygonAlpha = 0x1f;
    return 1;
}
