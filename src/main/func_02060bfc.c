#include "types.h"

extern u8 *func_020cb59c(s32 a);
extern u8 *func_020b5424(s32 a, s32 b);

void func_02060bfc(s32 a, s32 b, u8 c)
{
    u8 *t = func_020cb59c(b);
    u8 *p = func_020b5424(a, 0x40);
    p[t[7]] = c;
}
