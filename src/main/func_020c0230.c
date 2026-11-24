#include "types.h"

extern u32 *data_02131168;
extern s32 func_020b5424(u32 a, s32 b);
extern s32 abs(s32 a);

s32 func_020c0230(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    u32 *c = data_02131168;
    s32 x = abs(func_020b5424(a, 0x2e) - func_020b5424(*c, 0x2e));
    s32 sa = x + abs(func_020b5424(a, 0x2f) - func_020b5424(*c, 0x2f));
    s32 y = abs(func_020b5424(b, 0x2e) - func_020b5424(*c, 0x2e));
    s32 sb = y + abs(func_020b5424(b, 0x2f) - func_020b5424(*c, 0x2f));
    if (sa < sb) return -1;
    if (sa > sb) return 1;
    return 0;
}
