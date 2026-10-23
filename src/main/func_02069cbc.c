#include "types.h"
typedef struct { u8 pad[8]; u8 f8; u8 f9; } T;
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char data_0211c588[];
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern T *func_020b4e18(s32 a, s32 b);
extern void func_02065db0(s32 a, s32 b);
extern void func_0206ebdc(s32 a);
extern s32 func_020643cc(u8 *p, s32 a);
extern void func_020ba9f8(s32 a, s32 b, s32 c, s32 d);
extern void *func_02059a0c(u8 *p, s32 a);
extern void func_0205e974(void *p, s32 a);
s32 func_02069cbc(S *self)
{
    s32 a, b, c, d, e, f;
    s32 id;
    void *p;
    s32 n, t;
    T *tt;
    func_01ff9218(self, data_0211c588, &a, &b, &c, &d, &e, &f);
    id = a;
    if (id == 0) {
        self->f208 = 0;
        goto out;
    }
    if (func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, id) != 0) {
        tt = func_020b4e18(a, 1);
        tt->f8 = b;
        tt->f9 = c;
        func_02065db0(a, (u8)d);
        func_0206ebdc(a);
        t = 1;
    w1:
        if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) == 0) {
            ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
            goto w1;
        }
    } else {
        func_020ba9f8(a, (u8)b, (u8)c, (u8)d);
        p = func_02059a0c(func_020672ec() + 0x1b8 + 0x9c00, a);
        func_0205e974(p, 1);
        t = 1;
    w2:
        if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, a) == 0 || *(u32 *)(func_020672ec() + 0x3000 + 0xdd0) != 0) {
            ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
            goto w2;
        }
        n = t = 1;
        for (;;) {
            n += f;
            if (e <= n) break;
            func_0205e974(p, (u8)n);
            ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
        }
        func_0205e974(p, (u8)e);
    }
    self->f208 = 1;
out:
    return 2;
}
