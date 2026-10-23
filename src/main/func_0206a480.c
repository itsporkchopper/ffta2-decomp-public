#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0x30]; s16 f30; u8 pad2[2]; s16 f34; } H;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020672ec(void);
extern const char data_0211c5dc[];
extern H *func_0205d828(s32, s32);
extern s32 func_02003124(V *, V *);
extern s32 func_02019d3c(s32, s32);
extern void func_0205c2f4(s32, H *, s16, s16, s16, s32);
extern s32 func_020643cc(s32, s32);
s32 func_0206a480(S *s)
{
    s32 a, b, c, d;
    V v1, v2;
    H *h;
    s32 r;
    func_01ff9218(s, data_0211c5dc, &a, &b, &c, &d);
    h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        v1.x = h->f30 << 12;
        v1.z = h->f34 << 12;
        v2.x = (b * 32 + 16) << 12;
        v2.z = (c * 32 + 16) << 12;
        v2.y = 0;
        v1.y = 0;
        r = func_02003124(&v1, &v2);
        r = func_02019d3c(r, d);
        func_0205c2f4(func_020672ec() + 0x1b8 + 0x9c00, h, b * 32 + 16, c * 32 + 16, (s16)(r >> 12), 1);
        for (;;) {
            if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) != 0) break;
            (*(T **)(func_020672ec() + 0xc90c))->f0c(1);
        }
    }
    return 2;
}
