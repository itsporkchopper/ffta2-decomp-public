#include "types.h"
typedef struct { u16 h0; u8 b2; u8 b3; } E;
typedef struct { u32 pad : 22; u32 f : 1; u32 pad2 : 9; } F;
typedef struct { u8 pad[0x88]; E e[1]; } O;
typedef struct { u32 a, b; u32 f8; } X;
extern X *func_020b1888(void *a, s32 b);
extern void func_020b0dd4(void *a, u32 b, void *c, s32 d);
extern void func_020b0b7c(void *a, u32 b);
extern void func_020b020c(void *a, u32 b, s32 c);
extern void func_020afb64(void *a, u8 b);
extern void func_020afc78(void *a, u32 b, u32 c);
s32 func_020ff364(O *o, void *p, s32 unused, s32 idx)
{
    E *e = &o->e[idx];
    u32 on;
    u8 *src;
    u32 w;
    X *x;
    void *y;
    w = (u32)(src = 0);
    switch (e->b2) {
    case 0:
        on = 0;
        break;
    case 1:
        on = 1;
        if (((struct { s32 pad : 1; s32 f : 1; s32 pad2 : 30; } *)((u8 *)o + 0xd8))->f != 0) idx--;
        w = *((u8 *)o + idx + 0xba);
        src = (u8 *)*(u32 *)((u8 *)o + 0xc0) + (idx << 7);
        break;
    }
    x = func_020b1888(p, 3);
    x->f8 = (x->f8 & ~0x400000) | ((on & 1) << 22);
    if (on != 0) {
        func_020b0dd4(x, 0, src, 0x80);
        func_020b0b7c(x, w);
    }
    func_020b020c(func_020b1888(p, 4), e->h0, 0);
    y = func_020b1888(p, 5);
    func_020afb64(y, on);
    if (on != 0) func_020afc78(y, 0, e->b3);
    return 1;
}
