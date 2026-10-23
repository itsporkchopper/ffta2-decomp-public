#include "types.h"
extern u8 data_02119bd6[];
extern u8 data_02119bd7[];
extern u8 data_02119bd8[];
extern u8 data_02119bd9[];
#pragma opt_strength_reduction off
s32 func_02045908(u8 *p) {
    u32 i = 0;
    u32 k;
    u32 k2;
    u8 *l0;
    u8 *l1;
    u8 c;
    goto condi;
bodyi:
    c = p[0];
    if (c == data_02119bd6[i * 16] && p[1] == data_02119bd7[i * 16]) return i;
    k = 0;
    l0 = data_02119bd8 + i * 16;
    l1 = data_02119bd9 + i * 16;
    goto condk;
bodyk:
    if (l0[k * 2] == 0xff) goto nexti;
    k2 = k * 2;
    if (c == l0[k * 2] && p[1] == *(u8 *)(k2 + (u32)l1)) return i;
    k++;
condk:
    if (k < 6) goto bodyk;
nexti:
    i++;
condi:
    if (i < 7) goto bodyi;
    return -1;
}
