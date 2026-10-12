#include "types.h"

extern u8 *data_ov005_02138dc0;
extern void func_0205361c(void *);

#pragma opt_strength_reduction off
void func_ov005_02134778(s32 a)
{
    int i;
    if (a != 0) {
        i = 0;
        goto c1;
    b1:
        func_0205361c(data_ov005_02138dc0 + 0x390 + i * 4);
        i++;
    c1:
        if (i < *(s32 *)(data_ov005_02138dc0 + 0x3d0)) goto b1;
        *(s32 *)(data_ov005_02138dc0 + 0x3d0) = 0;
    } else {
        i = 2;
        goto c2;
    b2:
        func_0205361c(data_ov005_02138dc0 + 0x390 + i * 4);
        i++;
    c2:
        if (i < *(s32 *)(data_ov005_02138dc0 + 0x3d0)) goto b2;
        *(s32 *)(data_ov005_02138dc0 + 0x3d0) = 2;
    }
}
#pragma opt_strength_reduction reset
