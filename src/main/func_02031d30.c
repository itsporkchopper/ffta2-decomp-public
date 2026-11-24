#include "types.h"
extern s32 func_020313d0(void *o);
extern void EfxElement_RefreshTransformedPosition(void *o);
s32 func_02031d30(void *o)
{
    s32 r = func_020313d0(o);
    if (r == 0) return r;
    EfxElement_RefreshTransformedPosition(o);
    return r;
}
