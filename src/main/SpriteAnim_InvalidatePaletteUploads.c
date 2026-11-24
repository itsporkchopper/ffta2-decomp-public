#include "types.h"

typedef struct {
    u8 b[0x44];
} E;

#pragma opt_strength_reduction off
void SpriteAnim_InvalidatePaletteUploads(u8 *o)
{
    u32 i = 0;
    goto c;
b:
    ((E *)o)[i].b[0x5a] = 0xff;
    i++;
c:
    if (i < 4) goto b;
    *(u32 *)(o + 0x144) &= ~0x2000;
}
