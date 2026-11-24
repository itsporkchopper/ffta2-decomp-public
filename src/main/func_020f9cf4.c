#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void func_020f9d18(void *);
u32 func_020f9cf4(void *o)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    func_020f9d18(o);
    return r;
}
