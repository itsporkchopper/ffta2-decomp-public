#include "types.h"

extern u8 data_0212eb18[];
extern u32 data_0212eb1c[];
extern u32 data_0212eb2c[];
extern void func_02086da0(void);

#pragma opt_strength_reduction off
void func_020882ec(void)
{
    s32 i;

    func_02086da0();
    i = 0;
    goto cond;
body:
    if (data_0212eb18[i] != 0) {
        switch (i) {
        case 0:
            *(vu32 *)0x04001010 = (data_0212eb1c[i] & 0x1ff) | ((data_0212eb2c[i] << 16) & (0x1ff << 16));
            break;
        case 1:
            *(vu32 *)0x04001014 = (data_0212eb1c[i] & 0x1ff) | ((data_0212eb2c[i] << 16) & (0x1ff << 16));
            break;
        case 2:
            *(vu32 *)0x04001018 = (data_0212eb1c[i] & 0x1ff) | ((data_0212eb2c[i] << 16) & (0x1ff << 16));
            break;
        case 3:
            *(vu32 *)0x0400101c = (data_0212eb1c[i] & 0x1ff) | ((data_0212eb2c[i] << 16) & (0x1ff << 16));
            break;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
}
