#include "types.h"
extern u8 *data_02131168;
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c0450(u16 *a, u16 *b)
{
    u8 *t = data_02131168 + 0xc + 0x11000;
    u32 x = *a;
    u32 y = *b;
    if (t[x * 4] > t[y * 4]) return -1;
    if (t[x * 4] < t[y * 4]) return 1;
    return func_020c08a0(a, b);
}
