#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_0205361c(u8 *);

#pragma opt_strength_reduction off
void func_ov004_02138768(void)
{
    int i = 0;
    goto cond;
body:
    func_0205361c(data_ov004_0213e0c8.p + 0x9ac + i * 4);
    i++;
cond:
    if (i < *(int *)(data_ov004_0213e0c8.p + 0x9ec)) goto body;
    *(int *)(data_ov004_0213e0c8.p + 0x9ec) = 0;
}
