#include "types.h"
extern u8 data_0211d370[];
extern u8 *data_02131168;
extern void func_01ff9218(u32 a, u8 *fmt, u32 *p, u32 *q, u32 *r);
extern void func_020c39e8(u8 *g, u32 a, u32 b, u32 c);
s32 func_020c1364(u32 o)
{
    u32 y, z, x;
    func_01ff9218(o, data_0211d370, &x, &y, &z);
    func_020c39e8(data_02131168, (u16)x, (u8)y, (u8)z);
    return 2;
}
