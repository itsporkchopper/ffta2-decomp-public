#include "types.h"
extern void func_02094eb4(u32, u32, u32, u32, u32);
s32 func_0209d5b4(void *o, u8 *p)
{
    s32 b4 = p[4];
    s32 b3 = p[3];
    func_02094eb4(p[2], b3 & 0xf, (b3 >> 4) & 0xf, b4 & 0xf, (b4 >> 4) & 0xf);
    return 0x10;
}
