#include "types.h"

extern u32 sSysState;
extern void WH_ChangeSysState(s32 a);

s32 WH_EndScan(void)
{
    if (sSysState != 2) return 0;
    WH_ChangeSysState(3);
    return 1;
}
