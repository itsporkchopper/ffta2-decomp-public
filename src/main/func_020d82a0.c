#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dc88[];
extern u32 func_0201955c(s32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 f0c, f0d, p[2]; E e[1]; } W;
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 func_020d82a0(S *s)
{
    s32 a, b, c;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dc88, &a, &b, &c);
    w->e[w->f0c].x = func_0201955c(a);
    w->e[w->f0c].y = func_0201955c(b);
    w->e[w->f0c].z = func_0201955c(c);
    w->f0c++;
    s->f208 = w->f0c;
    return 2;
}
