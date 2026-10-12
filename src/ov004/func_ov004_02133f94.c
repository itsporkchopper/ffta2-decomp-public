#include "types.h"
void func_ov004_02133f94(u16 *map, u32 x, u32 y, u16 v, u16 w) {
    u32 idx = x + y * 32;
    u16 *q;
    map[idx] = v;
    q = map + idx;
    q[1] = v;
    q[32] = w;
    q[33] = w;
}
