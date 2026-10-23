#include "types.h"
extern void func_020d0c20(u32, s32);
s32 func_0209d2c4(void *o, u8 *p)
{
    s32 f = p[4] != 0;
    func_020d0c20((u16)(p[2] | (p[3] << 8)), f);
    return 0x10;
}
