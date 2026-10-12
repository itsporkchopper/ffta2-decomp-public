#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern int func_020e8b6c(void);

#pragma opt_strength_reduction off
int func_ov004_02137ca4(int v)
{
    int i = 0;
    goto cond;
body:
    if (v == *(s8 *)(data_ov004_0213e0c8.p + i * 8 + 0x924)) goto done;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
done:
    return i;
}
