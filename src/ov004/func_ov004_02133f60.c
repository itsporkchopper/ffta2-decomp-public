#include "types.h"
void func_ov004_02133f60(u16 *map, s32 x, s32 y, s32 val, u16 base) {
    u16 *p;
    s32 idx = x + y * 32;
    map[idx] = (base + val) | 0x5000;
    p = map + idx;
    p[32] = (base + 0x20 + val) | 0x5000;
}
