#include "types.h"

typedef struct { u8 pad[0xc]; s32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30; } Q;
typedef struct { u8 p0[6]; u8 f6; u8 p7[9]; u8 f10; u8 f11; u16 f12; u8 p14[0x24]; s32 f38; } R;
extern u8 gMapCursorTileTextureLookupNameStorage[];
extern R *UiTexture_FindByName(void *);
extern u8 *UiTexture_GetPaletteAddress(R *, s32);

s32 Map_ConfigureCursorTileTexture(s32 *q)
{
    R *r = UiTexture_FindByName(gMapCursorTileTextureLookupNameStorage);
    Q *o = (Q *)q;
    u32 n;
    s32 v;
    if (r == 0) return 0;
    v = r->f6;
    o->f0c = v;
    o->f10 = 1;
    v = r->f10;
    o->f14 = v;
    v = r->f11;
    o->f18 = v;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 1;
    v = r->f38;
    o->f28 = v;
    v = o->f0c;
    o->f2c = v;
    n = r->f12;
    o->f30 = (s32)(UiTexture_GetPaletteAddress(r, 0) + n * 5);
    q[0] = 0;
    *(u8 *)&q[1] = 0x1f;
    return 1;
}
