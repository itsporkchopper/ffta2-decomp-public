#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct {
    u32 f0; u32 f4; u32 f8; u32 fc;
    s16 f10; s16 f12; u32 f14; u32 f18; u32 f1c;
    u32 b0 : 1; u32 b1 : 2; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} A;
extern u32 func_02085774(u16 a);
extern void func_02084e74(u16 a, void *b);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_02054da8(A *a, void *b);
extern void func_0205370c(u32 h);
extern u32 func_0205355c(u32 h);
extern void func_0203b700(s32 a);
extern u32 func_02053a58(u32 h);
extern void func_0205361c(u32 *h);
u32 func_020499a4(u32 a, s32 b, s32 c, O *o)
{
    u8 B[0x10];
    A x;
    u32 h;
    u32 r;
    u32 run;
    func_02085774((u16)a);
    func_02084e74((u16)a, B);
    func_02009594(&x, 0, 0x24);
    x.f10 = 0x7fff;
    x.b3 = 1;
    x.b3 = 0;
    x.b5 = 1;
    x.f1c = 1;
    x.f0 = 1;
    x.f8 = 1;
    x.f12 = 0x40;
    x.f18 = 0;
    x.b0 = (b >= 0);
    if (c != 0) x.f18 = 0;
    x.f4 = 0;
    x.fc = 0;
    h = func_02054da8(&x, B);
    func_0205370c(h);
    do { o->f(1); } while (func_0205355c(h) != 3);
    r = 1;
    func_0203b700(b);
    run = r;
    for (;;) {
        o->f(1);
        switch (func_0205355c(h)) {
        case 7: r = func_02053a58(h); break;
        case 9: r = 0xfe; break;
        case 5: func_0205361c(&h); break;
        case 6: run = 0; break;
        default: break;
        }
        if (run == 0) break;
    }
    o->f(1);
    return r;
}
