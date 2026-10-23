#include "types.h"
extern u32 func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020fd828(void);
void func_020fd914(u32 a)
{
    struct { u32 a; u32 pad; void *p; u32 pad2; } s;
    s.a = a;
    s.p = &s;
    func_020b1cfc(0, 0x80, func_020fd828, &s.pad);
}
