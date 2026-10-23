#include "types.h"

extern s32 func_020b5424(s32 a, s32 b);

s32 func_02060b98(s32 a)
{
    if (func_020b5424(a, 0x33) == 0) return 0;
    return (s16)func_020b5424(a, 0x33);
}
