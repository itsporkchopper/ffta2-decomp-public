#include "types.h"

extern u8 *UiTexture_GetPaletteAddress(u8 *, s32);

typedef struct {
    u8 pad[0xc];
    u32 textureFormat;
    u8 pad2[0x1c];
    u32 paletteFormat, paletteAddress;
} MapHighlightMaterialView;

void Map_ApplyTileHighlightPalette(u16 *highlightGrid, u8 *textureEntry, MapHighlightMaterialView *material, s32 mode)
{
    u32 paletteBankIndex;
    u32 paletteBankBase;
    u32 paletteAddressShift;
    u32 paletteBankByteSize;
    if (textureEntry == 0) return;
    paletteBankBase = (u32)highlightGrid[1] >> 3;
    switch (mode) {
    case 1: paletteBankIndex = paletteBankBase + 0xe; break;
    case 2: paletteBankIndex = paletteBankBase + 0x15; break;
    case 3: paletteBankIndex = paletteBankBase + 0x1c; break;
    default: paletteBankIndex = paletteBankBase + 0xe; break;
    }
    material->paletteFormat = material->textureFormat;
    paletteBankByteSize = *(u16 *)(textureEntry + 0x12);
    material->paletteAddress = (u32)UiTexture_GetPaletteAddress(textureEntry, 0) + paletteBankIndex * paletteBankByteSize;
    paletteAddressShift = 4 - (material->paletteFormat == 2);
    *(vu32 *)0x40004ac = material->paletteAddress >> paletteAddressShift;
}
