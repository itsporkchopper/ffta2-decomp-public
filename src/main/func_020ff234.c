#include "types.h"
extern u32 func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020ff11c(void);
void func_020ff234(u32 a)
{
    struct { u32 a; u32 f4; void *f8; u32 fc; } s;
    s.a = a;
    s.f8 = &s;
    func_020b1cfc(0, 0xa8, func_020ff11c, &s.f4);
}
