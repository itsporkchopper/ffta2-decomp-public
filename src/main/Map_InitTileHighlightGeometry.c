#include "types.h"

extern void MI_CpuFill8(void *, s32, s32);
extern u8 gMapTileHighlightGeometryTextureNameStorage[];
extern u16 *UiTexture_FindByName(u8 *);
extern u16 *UiTexture_GetRect(u16 *, s32);

typedef struct {
    u8 pad0[4];
    u16 f4, f6, f8;
    u8 fa, fb;
    u32 flag : 1;
} O;

typedef struct { u8 pad[4]; u32 f4; } I;

s32 Map_InitTileHighlightGeometry(O *o, I *in)
{
    s32 b, a;
    u16 *r;
    MI_CpuFill8(o, 0, 0x30);
    o->f8 = 0x7fff;
    o->fa = 0x1f;
    if (in->f4 & 0x40) {
        if (in->f4 & 0x100) {
            o->fb = 4;
            a = 0x14;
            b = 2;
        } else {
            o->fb = 3;
            a = 0x13;
            b = 1;
        }
        if (in->f4 & 0x80) {
            o->flag = 1;
        }
    } else {
        o->fb = 2;
        a = 0x12;
        b = 0;
    }
    r = UiTexture_FindByName(gMapTileHighlightGeometryTextureNameStorage);
    if (r == 0) return 7;
    r = UiTexture_GetRect(r, a);
    if (r == 0) return 7;
    o->f4 = r ? r[0] : 0;
    o->f6 = r ? r[1] : 0;
    return b;
}
