#include "types.h"

extern s32 func_020313d0(void);
extern void func_020e8008(void *p);

s32 func_020e7fe4(void *p)
{
    s32 r = func_020313d0();
    if (r == 0) return r;
    func_020e8008(p);
    return r;
}
