#include "types.h"

void func_ov005_021347f8(u16 *buf, s32 a, s32 b, s32 n)
{
    u16 *p;
    s32 t = n / 10; s32 i = a + b * 32; s32 o = n % 10;
    p = buf + i; buf[i] = (t + 0x2c0) | 0x5000; 
    p[1] = (o + 0x2c0) | 0x5000; p[32] = (t + 0x2e0) | 0x5000; p[33] = (o + 0x2e0) | 0x5000;
}
