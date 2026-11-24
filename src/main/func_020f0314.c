#include "types.h"
extern u32 EfxElement_UpdateCommonState();
extern void func_020f0338(u32);
u32 func_020f0314(u32 a)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    func_020f0338(a);
    return r;
}
