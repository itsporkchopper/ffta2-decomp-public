#include "types.h"
typedef struct { u8 pad[0x5a2]; u16 a; } M;
extern u8 *data_ov004_0213e0c8;
#pragma opt_strength_reduction off
void func_ov004_02133fb8(s32 flag) {
    u8 *g = data_ov004_0213e0c8;
    s32 i;
    u16 *m;
    m = *(u16 **)(g + 0x60);
    i = 0;
    if (flag != 0) goto c2;
    goto c1;
b1:
    ((M *)(m + i))->a = (i + 0xb9) | 0x2000;
    ((M *)(m + (i + 0x20)))->a = (i + 0xd9) | 0x2000;
    i++;
c1:
    if (i < 6) goto b1;
    return;
b2:
    ((M *)(m + i))->a = ((M *)(m + (i - 10)))->a;
    ((M *)(m + (i + 0x20)))->a = ((M *)(m + (i + 0x16)))->a;
    i++;
c2:
    if (i < 6) goto b2;
}
