#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "types.h"

typedef struct {
    u8 pad0[0x38];
    u32 f38;
    u32 f3c;
    u8 pad40[4];
    u32 f44;
    u16 f48_0 : 1;
    u16 f48_1 : 3;
    u8 pad4a[0x54 - 0x4a];
} S;

typedef struct {
    u32 pad0[0x30 / 4];
    u32 f30, f34, f38, pad3c;
} Slot;

typedef struct {
    u8 pad0[4];
    s8 *f4;
    u8 pad8[0x10];
    s8 *f18;
    u8 pad1c[4];
    u32 *f20;
    u8 pad24[8];
    u32 *f2c;
    u8 pad30[8];
    u32 *f38;
    Slot *f3c;
} Obj;

extern s32 EfxAux_FindPlaybackResourceIndex(Obj *, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxAux_DrawSpriteFrame(u32, S *, u32, u32);

void EfxAux_DrawPlaybackNode(Obj *o, u32 *src, s32 idx, u32 flag)
{
    S s;
    s32 a, b;

    a = o->f4[idx];
    b = EfxAux_FindPlaybackResourceIndex(o, o->f18[a]);
    MI_CpuFill8(&s, 0, 0x54);
    s.f3c = o->f2c[idx];
    if (flag != 0) {
        o->f3c[a].f30 = src[4];
        o->f3c[a].f34 = src[5];
        o->f3c[a].f38 = src[6];
    } else {
        o->f3c[a].f30 = src[3];
        o->f3c[a].f34 = src[4];
        o->f3c[a].f38 = src[5];
    }
    s.f38 = (u32)&o->f3c[a];
    s.f48_1 = 3;
    s.f44 = o->f38[a];
    EfxAux_DrawSpriteFrame(o->f20[b], &s, 0, flag);
}
