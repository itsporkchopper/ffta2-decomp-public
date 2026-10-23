#include "types.h"
extern void *func_020b1cfc(s32, s32, void *, void *);
extern s32 func_020f68b4();
void *func_020f6b74(u8 a, u32 b)
{
    struct { u32 pad; void *p; u32 pad2; } t;
    struct { u8 a; u32 b; } s;
    s.a = a;
    s.b = b;
    t.p = &s;
    return func_020b1cfc(0, 0xa0, func_020f68b4, &t);
}
