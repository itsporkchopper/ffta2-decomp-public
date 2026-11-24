#include "types.h"

typedef struct { s16 x, y; u8 z; } Out;
typedef struct { u32 a, b, c; } V3;

typedef struct B {
    u8 m[0x34];
    s32 f34;
    s32 f38;
    u8 f3c;
    u8 f3d;
} B;

typedef struct O {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[4];
    u8 f24[0x12];
    u8 f36;
    u8 pad37[9];
    u32 f40 : 1;
    u32 f40r : 31;
    B *f44;
    u8 pad48[0x1c];
    s32 f64;
    s16 f68;
    s16 f6a;
    s16 f6c;
    s16 f6e;
    s32 f70;
    s32 f74;
} O;

typedef struct {
    u8 pad0[0x3c];
    u16 f3c;
    u16 f3e;
    s32 f40;
    s32 f44;
    u8 f48;
    u8 f49;
} G;

extern V3 data_0211a9ec;
extern V3 data_0211a9f8;
extern G data_02130f4c;
extern B gUiRenderScratchContext;
extern void G3_MultMtx43(void *m);
extern s32 G3X_GetClipMtx(void *buf);
extern void MTX_Copy44To43_(void *src, void *dst);
extern void func_0203c118(void);
extern void G3_LoadMtx44(void);
extern void UiObj_GetTransitionRenderParameters(O *o, Out *out);
extern s32 UiObj_CallHandler(O *o, V3 *v);
extern void UiElements_Draw(void *a, B *b, s32 x, s32 y, s32 z);

static inline void trans(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x4000470 = x;
    *(vu32 *)0x4000470 = y;
    *(vu32 *)0x4000470 = z;
}

static inline void scale(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x400046c = x;
    *(vu32 *)0x400046c = y;
    *(vu32 *)0x400046c = z;
}

B *UiObj_RenderWithContext(O *o, B *p)
{
    V3 va = data_0211a9ec;
    V3 vb = data_0211a9f8;
    u32 buf[16];
    Out out;
    s32 t;
    s32 sa;
    s32 sb;

    UiObj_GetTransitionRenderParameters(o, &out);
    data_02130f4c.f48 = (out.z * p->f3c) >> 7;
    data_02130f4c.f3c = 0;
    data_02130f4c.f3e = 0;
    t = p->f38;
    data_02130f4c.f44 = t;
    data_02130f4c.f40 = o->f70 - t * 100;
    data_02130f4c.f49 = p->f3d;
    sa = o->f6c;
    sb = o->f6e;
    *(vu32 *)0x4000440 = 0;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x4000454 = 0;
    trans(out.x + (o->f1c + sa), out.y + (o->f1e + sb), 0);
    scale(o->f64, o->f64, 0x1000);
    trans(-sa, -sb, 0);
    G3_MultMtx43(p);
    while (G3X_GetClipMtx(buf) != 0) {
    }
    MTX_Copy44To43_(buf, &gUiRenderScratchContext);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    func_0203c118();
    G3_LoadMtx44();
    *(vu32 *)0x4000440 = 2;
    o->f44 = &gUiRenderScratchContext;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx43(&gUiRenderScratchContext);
    UiObj_CallHandler(o, &va);
    if (o->f40) {
        o->f36 = 0;
        UiElements_Draw(o->f24, o->f44, 0, 0, o->f64);
    }
    o->f44->f38 += 1;
    o->f44->f34 -= 100;
    UiObj_CallHandler(o, &vb);
    *(vu32 *)0x4000448 = 1;
    o->f44->f38 += 1;
    o->f44->f34 -= 100;
    o->f74 = o->f44->f34;
    o->f44 = 0;
    return &gUiRenderScratchContext;
}
