#include "types.h"
extern u8 data_0211d38c[];
extern u8 *data_02131168;
extern void func_01ff9218(u32 o, u8 *fmt, u32 *p);
extern void func_020c4110(u8 *g, u32 a);
s32 func_020c14d8(u32 o)
{
    u32 x;
    func_01ff9218(o, data_0211d38c, &x);
    func_020c4110(data_02131168, x);
    return 2;
}
