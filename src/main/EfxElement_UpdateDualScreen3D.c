#include "types.h"
extern u32 EfxElement_UpdateCommonState(void);
extern void EfxElement_UpdateDualScreen3DState(void *);
u32 EfxElement_UpdateDualScreen3D(void *o)
{
    u32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    EfxElement_UpdateDualScreen3DState(o);
    return r;
}
