#include "types.h"
extern u32 func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020fce0c(void);
void func_020fd044(u32 a, u32 b)
{
    struct { u32 x; u32 a; u32 b; } s;
    s.a = a;
    s.b = b;
    func_020b1cfc(0, 0xe0, func_020fce0c, &s);
}
