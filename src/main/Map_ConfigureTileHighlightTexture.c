#include "types.h"

extern u8 gMapTileHighlightTextureLookupNameStorage[];
extern u8 *UiTexture_FindByName(u8 *);
extern u8 *UiTexture_GetPaletteAddress(u8 *, s32);

typedef struct {
    u32 polygonMode; u8 alpha; u8 pad[7];
    u32 textureFormat, textureCoordinateGeneration, textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, paletteZeroTransparent, textureAddress, paletteFormat, paletteAddress;
} MapHighlightMaterialView;

u8 *Map_ConfigureTileHighlightTexture(MapHighlightMaterialView *material)
{
    u8 *textureEntry = UiTexture_FindByName(gMapTileHighlightTextureLookupNameStorage);
    u16 paletteBankByteSize;
    if (textureEntry == 0) return 0;
    material->textureFormat = textureEntry[6];
    material->textureCoordinateGeneration = 1;
    material->textureWidthCode = textureEntry[0x10];
    material->textureHeightCode = textureEntry[0x11];
    material->textureRepeatMode = 0;
    material->textureFlipMode = 0;
    material->paletteZeroTransparent = 1;
    material->textureAddress = *(u32 *)(textureEntry + 0x38);
    material->paletteFormat = material->textureFormat;
    paletteBankByteSize = *(u16 *)(textureEntry + 0x12);
    material->paletteAddress = (u32)UiTexture_GetPaletteAddress(textureEntry, 0) + paletteBankByteSize * 14;
    material->polygonMode = 0;
    material->alpha = 0x1f;
    return textureEntry;
}
