#include "types.h"

extern void func_ov013_0213558c(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Reset(void);
extern s32 func_ov013_0213706c(void *f, s32 a);

s32 func_ov013_02135554(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = func_ov013_0213706c(func_ov013_0213558c, 0);
    if (r == 2) return 1;
    WH_SetError(r);
    WirelessManager_Reset();
    return 0;
}
