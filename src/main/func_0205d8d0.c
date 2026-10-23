#include "types.h"
extern u32 func_020b5424(void *a, s32 b);
extern u32 func_020b58a8(u32 a);
u32 func_0205d8d0(void *o)
{
    u8 v = func_020b5424(o, 0x43);
    if (v == 0) return 0;
    return func_020b58a8(v);
}
