#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char data_0211c510[];
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern H *func_0205d828(u8 *a, s32 b);
extern s32 func_02068dfc(void *self, s32 x);
extern s32 func_020927b4(void *p);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02093394(void *h, void *buf, s32 a, s32 b);
extern s32 func_020b5424(s32 a, s32 b);
extern void func_0205dac0(H *h, void *buf, s32 a, s32 b, s32 c);
extern void func_0206087c(u8 *a, H *h, void *buf, s32 d, void *v);
s32 func_02068f4c(void *self)
{
    s32 a, b, c, d;
    u8 buf[0x100];
    H *h;
    s32 t;
    u8 *g;
    func_01ff9218(self, data_0211c510, &a, &b, &c, &d);
    h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        if (h->f0c0 == 0) {
            func_02068dfc(self, 0x108);
            t = 1;
        w:
            if (func_020927b4(h->f0c0) != 0) {
                ((V *)*(u32 *)(func_020672ec() + 0xc000 + 0x90c))->f0c(t);
                goto w;
            }
        }
        func_02009594(buf, 0, 0x100);
        func_02093394(h->f0c0, buf, (u8)b, (u8)c);
        t = func_020b5424(a, 0x2e);
        func_0205dac0(h, buf, (u8)t, (u8)func_020b5424(a, 0x2f), 0);
        g = func_020672ec();
        func_0206087c(g + 0x1b8 + 0x9c00, h, buf, d, *(void **)(func_020672ec() + 0xc000 + 0x90c));
    }
    return 2;
}
