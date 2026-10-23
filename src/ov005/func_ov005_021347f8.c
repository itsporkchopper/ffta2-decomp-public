#include "types.h"
void func_ov005_021347f8(u16 *buf, s32 a, s32 b, s32 n)
{
    s32 i = a + b * 32; s32 t = n / 10; u16 *p;
    p = (u16 *)((u8 *)buf + i * 2);
    *p = (t + 0x2c0) | 0x5000;
    p[1] = (n % 10 + 0x2c0) | 0x5000; p[32] = (t + 0x2e0) | 0x5000; p[33] = (n % 10 + 0x2e0) | 0x5000;
}
