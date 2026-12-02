#include "types.h"
typedef struct { s32 paletteAddress; s32 b; } E;
typedef struct { u8 pad[0x3c]; E palettes[8]; } UiTexturePaletteOwnerView;
s32 UiTexture_FindFreePaletteSlot(UiTexturePaletteOwnerView *texture) {
    s32 i;
    E *paletteEntry;
    if (texture == 0) {
        return -1;
    }
    paletteEntry = texture->palettes;
    i = 0;
    goto cond;
body:
    if (paletteEntry->paletteAddress == -1) {
        return i;
    }
    i++;
    paletteEntry++;
cond:
    if (i < 8) goto body;
    return -1;
}
