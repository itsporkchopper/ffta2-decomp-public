#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;

void func_ov004_02134814(void)
{
    s32 i = 0;
    s32 v = 4;
    goto cond;
body:
    ((s32 *)(data_ov004_0213e0c8.q + 0x68))[i] = v;
    i++;
cond:
    if (i < 6) goto body;
}
