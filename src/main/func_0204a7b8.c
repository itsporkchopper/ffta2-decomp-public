#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void func_0204a7dc(u32 p);
u32 func_0204a7b8(u32 p)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    func_0204a7dc(p);
    return r;
}
