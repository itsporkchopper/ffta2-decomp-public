#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void EfxElement_UpdateHBlankParameters(u32 p);
u32 func_0204a7b8(u32 p)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    EfxElement_UpdateHBlankParameters(p);
    return r;
}
