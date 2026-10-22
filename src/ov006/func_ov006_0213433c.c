#include "types.h"

void func_ov006_0213433c(u16 *buf, s32 x, s32 y, s32 n)
{
    s32 idx = x + y * 32;
    u16 *p;
    buf[idx] = (n / 10 + 0x2c0) | 0x5000;
    p = buf + idx;
    p[1] = (n % 10 + 0x2c0) | 0x5000;
    p[32] = (n / 10 + 0x2e0) | 0x5000;
    p[33] = (n % 10 + 0x2e0) | 0x5000;
}
