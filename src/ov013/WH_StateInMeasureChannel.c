#include "types.h"

extern u32 WM_GetAllowedChannel(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern u32 func_ov013_021358a0(void *f, u32 a);
extern void WH_StateOutMeasureChannel(void);

u16 WH_StateInMeasureChannel(u16 a)
{
    u32 m = WM_GetAllowedChannel();
    if (m == 0x8000) {
        WH_SetError(3);
        WH_ChangeSysState(9);
        return 3;
    }
    if (m == 0) {
        WH_SetError(0x16);
        WH_ChangeSysState(9);
        return 0x18;
    }
    goto cond;
body:
    a = a + 1;
    if (a > 0x10) return 0x18;
cond:
    if (!(m & (1 << (a - 1)))) goto body;
    return func_ov013_021358a0(WH_StateOutMeasureChannel, a);
}
