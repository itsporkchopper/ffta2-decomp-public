#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void func_020d1e80(u32);
u32 func_020d1e5c(u32 a)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    func_020d1e80(a);
    return r;
}
