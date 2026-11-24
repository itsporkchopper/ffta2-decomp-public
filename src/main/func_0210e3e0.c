#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

extern s32 data_02132bd8[];

extern void Obj_DestroyById(void *p);
extern void func_0210de1c(u32 idx, u32 a);

void func_0210e3e0(void)
{
    s32 i;
    i = 0;
    goto c;
b:
    if (data_02132bd8[i] != -1) Obj_DestroyById(&data_02132bd8[i]);
    data_02132bd8[i] = -1;
    ((u16 *)(data_02132bd8 + 10))[i] = -1;
    i++;
c:
    if (i < 10) goto b;
    i = 0;
    goto c2;
b2:
    if (i == 6) func_0210de1c((u8)i, 1);
    else func_0210de1c((u8)i, 3);
    i++;
c2:
    if (i < 7) goto b2;
}
