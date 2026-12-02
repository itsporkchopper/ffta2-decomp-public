#include "types.h"
typedef struct { s32 paletteAddress; s32 b; } E;
typedef struct { u8 pad[0x3c]; E palettes[8]; } UiTexturePaletteOwnerView;
s32 UiTexture_GetPaletteAddress(UiTexturePaletteOwnerView *texture, s32 paletteIndex) {
    return texture->palettes[paletteIndex].paletteAddress;
}
