#include "types.h"

extern void OS_GetMacAddress(u16 *p);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02135758(s32 a);
extern u32 data_ov013_0213e570;
extern u16 data_ov013_0213e56c;
extern u16 data_ov013_0213e56a;

#pragma opt_propagation off
s32 func_ov013_02135688(void)
{
    u16 t[3];
    s32 r;
    u16 a;
    u16 b;
    u16 c;
    u32 g;
    OS_GetMacAddress(t);
    c = t[2];
    g = *(u32 *)0x027ffc3c;
    a = t[0];
    b = t[1];
    data_ov013_0213e570 = (a + g + b + c) * 0x10dcd + 0x3039;
    data_ov013_0213e56c = 0;
    data_ov013_0213e56a = 0x65;
    WH_ChangeSysState(3);
    r = func_ov013_02135758(1);
    if (r == 0x18) {
        WH_SetError(0x18);
        WH_ChangeSysState(9);
        return 0;
    }
    if (r == 2) return 1;
    WH_SetError(r);
    WH_ChangeSysState(9);
    return 0;
}
