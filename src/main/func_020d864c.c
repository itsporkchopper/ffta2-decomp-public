#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern const char data_0211dcc4[];
extern void *func_020427d8(u32);
extern void func_02009594(void *, s32, u32);
extern void *func_020415d8(void *, void *);
typedef struct { u8 pad[0xc]; s32 fc; void *f10; s16 f14; u8 p[2]; s16 f18; } N;
typedef struct { u8 pad[0x11c]; void *f11c; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d864c(S *s)
{
    s32 a, b;
    s32 c;
    N *n;
    u32 sz;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dcc4, &a, &b, &c);
    sz = (b - 1) * 0x54;
    n = func_020427d8(sz + 0x70);
    func_02009594(n, 0, sz + 0x70);
    n->f14 = b;
    n->f10 = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    n->fc = a;
    n->f18 = c;
    w->f11c = func_020415d8(w->f11c, n);
    return 2;
}
