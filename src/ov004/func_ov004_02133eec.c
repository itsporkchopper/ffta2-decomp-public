#include "types.h"
void func_ov004_02133eec(u16 *map, s32 x, s32 y, s32 val, u16 base) {
    u16 *p;
    s32 idx, tens, ones;
    ones = val % 10;
    tens = val / 10;
    idx = x + y * 32;
    map[idx] = (base + tens) | 0x5000;
    p = map + idx;
    p[1] = (base + ones) | 0x5000;
    p[32] = (base + 0x20 + tens) | 0x5000;
    p[33] = (base + 0x20 + ones) | 0x5000;
}
