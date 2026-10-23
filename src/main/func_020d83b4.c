#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dc9c[];
typedef struct { u8 pad[0xc]; s8 f0c, f0d; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d83b4(S *s)
{
    s32 a, b;
    W *w = s->f2d0;
    func_01ff9218(s, data_0211dc9c, &a, &b);
    w->f0d = a;
    w->f0c = b + a;
    return 2;
}
