#include "types.h"
extern void func_020261f4(u32, u32, u32);
s32 func_0209d708(void *o, u8 *p)
{
    func_020261f4(p[2], p[3] & 0xf, (p[3] >> 4) & 0xf);
    return 0x10;
}
