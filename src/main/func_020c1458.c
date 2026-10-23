#include "types.h"
extern u8 data_0211d384[];
extern u8 *data_02131168;
extern void func_01ff9218(u8 *o, u8 *fmt, u32 *p);
extern u32 func_020c3ef4(u8 *g, u32 a);
s32 func_020c1458(u8 *o)
{
    u32 x;
    func_01ff9218(o, data_0211d384, &x);
    *(u32 *)(o + 0x208) = func_020c3ef4(data_02131168, x);
    return 2;
}
