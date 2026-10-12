#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;

#pragma opt_strength_reduction off
void func_ov004_0213acc4(void)
{
    int i = 0;
    int z = i;
    goto cond;
body:
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x80) = z;
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x8c) = z;
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x86) = z;
    *(u8 *)(data_ov004_0213e0c8.p + i + 0x92) = z;
    *(u32 *)(data_ov004_0213e0c8.p + i * 4 + 0x98) = z;
    *(u32 *)(data_ov004_0213e0c8.p + i * 4 + 0xb0) = z;
    i++;
cond:
    if (i < 6) goto body;
}
