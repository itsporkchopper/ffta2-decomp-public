#include "types.h"

extern s8 *func_020b5424(s32 a, s32 b);
extern s32 func_020635d0(s32 a, s32 b);

s32 func_02060c2c(s32 a, s32 b, s32 c)
{
    s8 *p = func_020b5424(a, 0x40);
    if (func_020635d0(a, b) != 0) return p[c];
    return 0;
}
