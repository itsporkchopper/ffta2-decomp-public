#include "types.h"
extern void func_02094eb4(u32, u32, u32, u32, u32);
s32 func_0209d5b4(void *o, u8 *p)
{
s32 b3 = p[3];
s32 b4 = p[4];
u8 a = p[2];
u8 x = b3 & 0xf;
u8 y = (b3 >> 4) & 0xf;
u8 z = b4 & 0xf;
u8 w = (b4 >> 4) & 0xf;
func_02094eb4(a, x, y, z, w);
return 0x10;
}
