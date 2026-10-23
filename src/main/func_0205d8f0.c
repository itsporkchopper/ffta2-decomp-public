#include "types.h"
extern u32 func_020b4e18(void *a, s32 b);
void func_0205d8f0(void *o, void *p)
{
    u8 v;
    if (p == 0) v = 0; else v = func_020b4e18(p, 2);
    ((u8 *)func_020b4e18(o, 1))[0x22] = v;
}
