#include "types.h"

extern u8 *data_ov005_02138dc0;
extern u8 data_021318e4[];
extern s32 data_021318a8;
extern u8 *func_020cb6c4(s32);
extern s32 func_020d0bf8(s32);
extern s32 func_020e8b6c(void);

#pragma opt_strength_reduction off
void func_ov005_02135c10(u8 v)
{
    s32 i;
    u8 *p = func_020cb6c4(v);
    u32 h = *(u16 *)(p + 0x2a);
    if (h != 0) {
        if (func_020d0bf8(h) != 0) return;
    }
    i = 0;
    goto c1;
b1:
    if (data_021318e4[i] == v) goto out;
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
out:
    if (i != func_020e8b6c()) return;
    if (i >= *(s32 *)(data_ov005_02138dc0 + 0xc)) return;
    data_021318e4[data_021318a8] = v;
    data_021318a8 = data_021318a8 + 1;
}
#pragma opt_strength_reduction reset
