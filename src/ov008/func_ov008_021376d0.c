#include "types.h"

extern u32 data_ov008_02139b54[];
extern u32 func_020a2120(u32 a, u32 b);

void func_ov008_021376d0(void)
{
    s32 i = 0;
    goto cond;
body:
    data_ov008_02139b54[i] = func_020a2120(1, 0x80);
    i++;
cond:
    if (i < 3) goto body;
}
