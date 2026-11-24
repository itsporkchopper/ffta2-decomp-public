#include "types.h"
extern s32 EfxElement_UpdateCommonState(void *o);
extern void func_02032ce4(void *o);
s32 func_02032cc0(void *o)
{
    s32 r = EfxElement_UpdateCommonState(o);
    if (r == 0) return r;
    func_02032ce4(o);
    return r;
}
