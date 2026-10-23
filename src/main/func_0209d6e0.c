#include "types.h"
extern void func_020951fc(u32, u32, u32);
s32 func_0209d6e0(void *o, u8 *p)
{
    func_020951fc(p[2] & 0xf, p[3] & 0xf, (p[3] >> 4) & 0xf);
    return 0x10;
}
