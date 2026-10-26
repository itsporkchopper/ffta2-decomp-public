#include "types.h"

typedef struct Obj {
    u8 pad0[0x1c]; s16 f1c; s16 f1e;
    u8 pad1[0x44 - 0x20]; void *p44;
    u8 pad2[0x6b - 0x48]; u8 f6b; u8 pad6c[3]; u32 f70;
} Obj;
typedef struct G {
    u8 pad0[0xe8]; void *fe8; s32 fec; s32 ff0;
    u8 pad1[0x100 - 0xf4]; s16 f100;
    u8 pad2[0x8880 - 0x102]; s16 f8880; s16 f8882; s16 f8884; s16 f8886; s16 f8888;
} G;
typedef struct {
    u8 pad0[8];
    s16 h8, ha, hc, he, h10, h12; u16 h14, h16; s16 h18;
    u8 b1a, b1b, b1c, b1d;
} S;
extern G *data_ov003_0213f0a0;
extern void func_020b27c4(Obj *o, u32 a);
extern u32 func_020b27f8(Obj *o, u32 a);
extern void func_02009594(void *, u32, u32);
extern void func_020a42d0(void *, void *, void *, s32);

#pragma opt_propagation off
u32 func_ov003_02136404(Obj *o, u32 *ev)
{
    S s;
    s32 r4;
    s32 r5;
    void *p;
    switch (ev[0]) {
    case 1:
        if (o != 0) o->f70 = 0x20000;
        func_020b27c4(o, 0x64);
        if (o != 0) o->f6b = 1;
        break;
    case 11:
        if (data_ov003_0213f0a0->fe8 == 0) break;
        o->f1c = data_ov003_0213f0a0->f8880 - data_ov003_0213f0a0->fec / 4096;
        o->f1e = data_ov003_0213f0a0->f8882 - data_ov003_0213f0a0->ff0 / 4096;
        if (data_ov003_0213f0a0->f100 == 9) {
            r5 = data_ov003_0213f0a0->f8888;
            r4 = data_ov003_0213f0a0->f8884 - r5;
        } else {
            r5 = data_ov003_0213f0a0->f8888;
            r4 = 0;
        }
        func_02009594(&s, 0, 0x20);
        s.h12 = 0;
        s.h14 = r5;
        s.b1b = 0x1f;
        s.h18 = 0x7fff;
        s.b1c = 0x1f;
        s.h10 = r4;
        s.h16 = data_ov003_0213f0a0->f8886;
        s.hc = s.h14;
        s.h8 = (u16)r4;
        s.he = s.h16;
        s.b1a = 1;
        p = o->p44;
        func_020a42d0(data_ov003_0213f0a0->fe8, &s, p, 1);
        break;
    default:
        return func_020b27f8(o, 0);
    }
    return 0;
}
