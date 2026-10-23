#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dc90[];
extern s32 func_020194e8(u32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 f0c, f0d, p[2]; E e[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
typedef struct { u32 x, y, z; } R;
extern R func_0204304c(E *, s32, s32);
s32 func_020d8328(S *s)
{
    s32 a;
    s32 *b, *c, *d;
    R r;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dc90, &a, &b, &c, &d);
    r = func_0204304c(&w->e[w->f0d], w->f0c - w->f0d, a);
    *b = func_020194e8(r.x);
    *c = func_020194e8(r.y);
    *d = func_020194e8(r.z);
    return 2;
}
