#include "types.h"

extern s32 func_ov013_021355b0(void);
extern void WH_ChangeSysState(s32 a);

void WirelessManager_Reset(void)
{
    if (func_ov013_021355b0() != 0) return;
    WH_ChangeSysState(10);
}
