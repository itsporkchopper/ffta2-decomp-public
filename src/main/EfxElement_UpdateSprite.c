#include "types.h"
typedef struct { u8 pad[0x2c]; u16 f2c; } Q;
typedef struct { u8 p0[0x10]; u8 *q; u8 p1[0x25a-0x14]; u8 f25a; } O;
extern s32 EfxElement_UpdateCommonState();
extern void EfxElement_UpdateSpriteCurvesAndTransform();
s32 EfxElement_UpdateSprite(O *o, s32 b, s32 c) {
    s32 r = EfxElement_UpdateCommonState(o);
    if (r == 0) return r;
    if (((u32)*(u16 *)(o->q + 0x12c) << 20) >> 31) {
        o->f25a = o->f25a + (c >> 12);
    }
    EfxElement_UpdateSpriteCurvesAndTransform(o);
    return r;
}
