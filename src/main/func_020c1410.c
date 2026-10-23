#include "types.h"
extern u8 data_0211d37c[];
extern u8 *data_02131168;
extern void func_01ff9218(u8 *o, u8 *fmt, u32 *p, u32 *q);
extern u32 func_020c3d00(u8 *g, u32 a, u32 b);
s32 func_020c1410(u8 *o)
{
    u32 x, y;
    func_01ff9218(o, data_0211d37c, &x, &y);
    *(u32 *)(o + 0x208) = func_020c3d00(data_02131168, x, y);
    return 2;
}
