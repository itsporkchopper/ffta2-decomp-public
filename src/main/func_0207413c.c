#include "types.h"

extern u32 func_020a0788(void);
extern void func_020cb068(u32 a);
extern void func_020727a0(u32 a, u32 b, u32 c);
extern void func_0206d8f4(u32 a);
extern u32 func_0205ea6c(u32 a, u32 b);
extern u32 func_02072480(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h, u32 i);
extern void func_0206fd30(void *a, void *b, u32 c);
extern void func_020479fc(u32 a, u32 b);
extern u32 func_02073f44(u32 a, u8 *b, u32 c, u32 d, void *e, u8 f, u8 g, u32 h, u32 i, u16 j, u32 k);

#pragma opt_propagation off
typedef struct { u32 w[4]; u32 lo : 6; u32 mid : 18; u32 m : 4; u32 hi : 4; } S;
typedef struct { u8 a; u8 b; u8 pad[2]; u32 c; } O;
typedef struct { u8 pad[0x30]; s16 x; s16 pad2; s16 y; } P;
typedef struct { u8 pad[0x930]; u32 f930; } W;

static inline s32 nz(u32 v){ switch (v) { default: return 1; case 0x10000001: return 0; } }

u32 func_0207413c(O *out, u8 *b, u32 c, P *d, u32 *e, S *src, u8 f, u8 g, u32 h)
{
    s32 gg;
    s32 ff;
    S s;
    u32 r;
    u32 tk;
    u32 buf[4];
    u32 flag;

    tk = func_020a0788();
    func_020cb068((u16)*e);
    ((W *)(b + 0xc000))->f930 &= ~1;
    flag = ((W *)(b + 0xc000))->f930 != 0;
    gg = (s8)g;
    ff = (s8)f;

    for (;;) {
        func_020727a0(c, (u16)*e, 4);
        func_0206d8f4(0);
        r = func_0205ea6c(c, 0);
        if (func_02072480((u32)b, c, r, (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), ff, gg, 1) == 0) {
            func_0206d8f4(flag);
            func_020727a0(c, (u16)*e, tk);
            func_020479fc(0, 1);
            return 0;
        }
        s = *src;
        s.lo = 0xb;
        s.m = f;
        s.hi = g;
        func_0206fd30(&s, buf, *(u32 *)(b + 0xc000 + 0x90c));
        func_0206d8f4(flag);
        out->c = buf[3];
        out->a = f;
        out->b = g;
        func_0206d8f4(flag);
        func_020727a0(c, (u16)*e, tk);
        if (!nz(buf[0])) {
            func_020479fc(0, 1);
            return 0;
        }
        if (func_02073f44((u32)out, b, c, (u32)d, buf, f, g, h, 0, 0, c) != 0) return 1;
    }
}
