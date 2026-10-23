#include "types.h"

typedef struct { s16 x, y; u8 z; } Out;
typedef struct { u32 a, b, c; } V3;

typedef struct O {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[4];
    u8 pad24[0x12];
    u8 f36;
    u8 pad37[9];
    u32 f40;
    struct P *f44;
    u8 pad48[0x18];
    s32 f60_;
    u8 pad_[0];
} O;

typedef struct P {
    u8 pad[0x34];
    s32 f34;
    s32 f38;
    u8 f3c;
    u8 f3d;
} P;

typedef struct {
    u32 f0;
    u32 pad4;
    u32 pad8;
    u8 pad_[0x30];
    u16 f3c;
    u16 f3e;
    s32 f40;
    s32 f44;
    u8 f48;
    u8 f49;
} G;

extern const V3 data_0211a9ec;
extern const V3 data_0211a9f8;
extern G data_02130f4c;
extern u8 data_02130f58[];
extern void func_02004c00(void);
extern s32 func_02004f78(void *buf);
extern void func_02001eec(void *src, void *dst);
extern void func_0203c118(void);
extern void func_02004bac(void);
extern void func_020b2d28(void *o, Out *out);
extern s32 func_020b2800(void *o, void *v);
extern void func_020b13b4(void *a, void *b, s32 x, s32 y, s32 z);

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

void func_020b2dc0(u8 *o, P *p)
{
    V3 va = data_0211a9ec;
    V3 vb = data_0211a9f8;
    u32 buf[16];
    Out out;
    s32 t;
    s32 sa;
    s32 sb;
    s32 na;

    func_020b2d28(o, &out);
    data_02130f4c.f48 = (out.z * p->f3c) >> 7;
    data_02130f4c.f3c = 0;
    data_02130f4c.f3e = 0;
    t = p->f38;
    data_02130f4c.f44 = t;
    data_02130f4c.f40 = *(s32 *)(o + 0x70) - t * 100;
    data_02130f4c.f49 = p->f3d;
    sa = *(s16 *)(o + 0x6c);
    sb = *(s16 *)(o + 0x6e);
    na = -sa;
    *(vu32 *)(0x4000440) = 0;
    *(vu32 *)(0x4000454) = 0;
    *(vu32 *)(0x4000440) = 2;
    *(vu32 *)(0x4000444) = 0;
    *(vu32 *)(0x4000454) = 0;
    trans(*(s16 *)(o + 0x1c) + sa + out.x, *(s16 *)(o + 0x1e) + sb + out.y, 0);
    scale(*(s32 *)(o + 0x64), *(s32 *)(o + 0x64), 0x1000);
    trans(na, -sb, 0);
    func_02004c00();
    while (func_02004f78(buf) != 0) {
    }
    func_02001eec(buf, data_02130f58);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    func_0203c118();
    func_02004bac();
    *(vu32 *)0x4000440 = 2;
    *(void **)(o + 0x44) = data_02130f58;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    func_02004c00();
    func_020b2800(o, &va);
    if (*(u32 *)(o + 0x40) & 1) {
        o[0x36] = 0;
        func_020b13b4(o + 0x24, *(void **)(o + 0x44), 0, 0, *(s32 *)(o + 0x64));
    }
    ((P *)*(void **)(o + 0x44))->f38 += 1;
    ((P *)*(void **)(o + 0x44))->f34 -= 100;
    func_020b2800(o, &vb);
    *(vu32 *)0x4000448 = 1;
    ((P *)*(void **)(o + 0x44))->f38 += 1;
    ((P *)*(void **)(o + 0x44))->f34 -= 100;
    *(s32 *)(o + 0x74) = ((P *)*(void **)(o + 0x44))->f34;
    *(void **)(o + 0x44) = 0;
}
