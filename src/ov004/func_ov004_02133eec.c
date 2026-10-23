#include "types.h"
void func_ov004_02133eec(u16 *map, s32 x, s32 y, s32 val, u16 base) {
    s32 idx = x + y * 32;
    u16 *p = map + idx;
    s32 tens = val / 10;
    s32 ones = val % 10;
    p[0] = (base + tens) | 0x5000;
    p[1] = (base + ones) | 0x5000;
    p[32] = (base + 0x20 + tens) | 0x5000;
    p[33] = (base + 0x20 + ones) | 0x5000;
}