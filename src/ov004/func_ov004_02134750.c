#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;
typedef struct { u8 pad[0x118]; } E;

#pragma opt_strength_reduction off
s32 func_ov004_02134750(void)
{
    u8 *g = data_ov004_0213e0c8.q;
    s32 i = 0;
    goto cond;
body:
    if (*(s8 *)(g + 0x96c) == *(s8 *)((u8 *)&((E *)g)[i] + 0x127)) return i;
    i++;
cond:
    if (i < 6) goto body;
    return i;
}
#pragma opt_strength_reduction reset
