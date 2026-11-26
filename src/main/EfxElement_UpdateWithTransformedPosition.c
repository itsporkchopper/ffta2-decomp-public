#include "types.h"
extern s32 EfxElement_UpdateCommonState(void *o);
extern void EfxElement_RefreshTransformedPosition(void *o);
s32 EfxElement_UpdateWithTransformedPosition(void *o)
{
    s32 r = EfxElement_UpdateCommonState(o);
    if (r == 0) return r;
    EfxElement_RefreshTransformedPosition(o);
    return r;
}
