#include "types.h"

typedef struct {
    u8 b[0x44];
} E;

#pragma opt_strength_reduction off
void SpriteAnim_InvalidatePaletteUploads(u8 *animation)
{
    u32 layerIndex = 0;
    goto c;
b:
    ((E *)animation)[layerIndex].b[0x5a] = 0xff;
    layerIndex++;
c:
    if (layerIndex < 4) goto b;
    *(u32 *)(animation + 0x144) &= ~0x2000;
}
