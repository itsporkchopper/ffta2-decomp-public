#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;

extern u32 gFrameCounter;
extern const s16 data_02114774[];
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern s32 UiObj_CallHandler(O *o, V3 *v);
extern u32 _u32_div_f(u32 a, u32 b);

s32 func_020b2380(O *o)
{
    V3 v;
    u32 s;
    u32 e;
    s32 ok;
    u32 q;

    if (o == 0) {
        return 1;
    }
    s = o->f63;
    if (s == 0xff) goto done;
    e = 0;
    ok = 1;
    if (o->slots[s].on != 0) {
        e = gFrameCounter - o->f5c;
        if (o->f58 > e) {
            o->f60 = 0x1000;
            ok = 0;
        }
    }
    if (ok != 0) {
        MI_CpuFill8(&v, 0, 12);
        if (s == 0) {
            o->f62 = 3;
            v.a = 5;
        } else {
            o->f62 = 1;
            v.a = 6;
        }
        UiObj_CallHandler(o, &v);
        o->f63 = 0xff;
        o->b8 = 0;
        return 1;
    }
    if (s == 1) {
        e = o->f58 - e;
    }
    q = _u32_div_f(e << 14, o->f58);
    o->f60 = data_02114774[((u16)q >> 4) * 2];
done:
    return 0;
}
