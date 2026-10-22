#include "types.h"

extern u8 data_ov007_021427a4[];
extern BOOL func_ov007_0213d4f4(u32 a, u8 *b);

#pragma opt_strength_reduction off
void func_ov007_0213e530(u8 *p)
{
    u8 *q = p + 2;
    u8 *t = data_ov007_021427a4;
    s32 i = 0;
    p[0] = 0;
    goto cond;
body:
    if (func_ov007_0213d4f4(t[i], q + p[0] * 6)) {
        p[0]++;
    }
    i++;
cond:
    if (i < 5) goto body;
}
