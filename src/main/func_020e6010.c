#include "types.h"
extern void *func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020b278c(void *o, s32 a, s32 b, s32 c, s32 d);
extern void func_020e2588(void);
void *func_020e6010(u32 arg)
{
    struct { u32 a; u32 v; u32 c; } s;
    void *r;
    s.v = arg;
    r = func_020b1cfc(0, 0xe4, func_020e2588, &s);
    func_020b278c(r, 0, 0, 0x100, 0xc0);
    return r;
}
