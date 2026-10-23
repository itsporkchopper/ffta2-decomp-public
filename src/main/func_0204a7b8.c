#include "types.h"
extern u32 func_020313d0(void);
extern void func_0204a7dc(u32 p);
u32 func_0204a7b8(u32 p)
{
    u32 r = func_020313d0();
    if (r == 0) return r;
    func_0204a7dc(p);
    return r;
}
