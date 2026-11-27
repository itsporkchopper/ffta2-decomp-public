#include "types.h"

extern u8 gMapTileHighlightTextureLookupNameStorage[];
extern u8 *UiTexture_FindByName(u8 *);
extern u8 *UiTexture_GetPaletteAddress(u8 *, s32);

typedef struct {
    u32 f0; u8 f4; u8 pad[7];
    u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} O;

u8 *Map_ConfigureTileHighlightTexture(O *o)
{
    u8 *r = UiTexture_FindByName(gMapTileHighlightTextureLookupNameStorage);
    u16 n;
    if (r == 0) return 0;
    o->f0c = r[6];
    o->f10 = 1;
    o->f14 = r[0x10];
    o->f18 = r[0x11];
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 1;
    o->f28 = *(u32 *)(r + 0x38);
    o->f2c = o->f0c;
    n = *(u16 *)(r + 0x12);
    o->f30 = (u32)UiTexture_GetPaletteAddress(r, 0) + n * 14;
    o->f0 = 0;
    o->f4 = 0x1f;
    return r;
}
