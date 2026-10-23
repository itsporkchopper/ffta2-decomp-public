#include "types.h"
extern u32 func_0209179c(u32);
extern void func_02042460(u32, u32);
s32 func_0209d1c8(void *o, u8 *p)
{
    u32 r = func_0209179c(1);
    if (r != 0) func_02042460(r, p[2]);
    return 0x10;
}
