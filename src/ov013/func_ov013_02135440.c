#include "types.h"

extern u32 sSysState;
extern u8 data_ov013_0213d220[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02138058(void *a, s32 b);

s32 func_ov013_02135440(void)
{
    s32 r;
    if (sSysState == 6) return 1;
    if (sSysState != 4) return 0;
    WH_ChangeSysState(6);
    r = func_ov013_02138058(data_ov013_0213d220, 0xd);
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}
