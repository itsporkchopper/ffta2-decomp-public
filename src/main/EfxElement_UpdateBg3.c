#include "types.h"

extern s32 EfxElement_UpdateCommonState(void);
extern void func_020e8008(void *p);

s32 EfxElement_UpdateBg3(void *p)
{
    s32 r = EfxElement_UpdateCommonState();
    if (r == 0) return r;
    func_020e8008(p);
    return r;
}
