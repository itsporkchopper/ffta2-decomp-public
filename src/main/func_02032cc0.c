#include "types.h"
extern s32 func_020313d0(void *o);
extern void func_02032ce4(void *o);
s32 func_02032cc0(void *o)
{
    s32 r = func_020313d0(o);
    if (r == 0) return r;
    func_02032ce4(o);
    return r;
}
