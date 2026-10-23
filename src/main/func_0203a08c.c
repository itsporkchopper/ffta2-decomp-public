#include "types.h"
#pragma opt_propagation off
void func_0203a08c(u8 *o) {
    u8 n = 0x10;
    s32 i;
    u32 z = 0;
    s32 m;
    o[0] = z;
    o[1] = z;
    o[2] = z;
    o[3] = n;
    m = n;
    if (m == 0) m = 0x10;
    i = 0;
    goto cond;
body:
    ((u32 *)(o + 0x14))[i] = 0;
    i++;
cond:
    if (i < m) goto body;
}
