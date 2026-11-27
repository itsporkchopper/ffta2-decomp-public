#include "types.h"

extern u8 *UiTexture_GetPaletteAddress(u8 *, s32);

typedef struct {
    u8 pad[0xc];
    u32 f0c;
    u8 pad2[0x1c];
    u32 f2c, f30;
} O;

void Map_ApplyTileHighlightPalette(u16 *a, u8 *b, O *o, s32 mode)
{
    u32 w;
    u32 n;
    u32 sh;
    u32 k;
    if (b == 0) return;
    n = (u32)a[1] >> 3;
    switch (mode) {
    case 1: w = n + 0xe; break;
    case 2: w = n + 0x15; break;
    case 3: w = n + 0x1c; break;
    default: w = n + 0xe; break;
    }
    o->f2c = o->f0c;
    k = *(u16 *)(b + 0x12);
    o->f30 = (u32)UiTexture_GetPaletteAddress(b, 0) + w * k;
    sh = 4 - (o->f2c == 2);
    *(vu32 *)0x40004ac = o->f30 >> sh;
}
