#include "types.h"

extern u32 sSysState;
extern void WH_ChangeSysState(s32 a);

s32 func_ov013_021350f8(void)
{
    if (sSysState != 2) return 0;
    WH_ChangeSysState(3);
    return 1;
}
