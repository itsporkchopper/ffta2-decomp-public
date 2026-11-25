#include "types.h"

extern s32 WH_StateInReset(void);
extern void WH_ChangeSysState(s32 a);

void WirelessManager_Reset(void)
{
    if (WH_StateInReset() != 0) return;
    WH_ChangeSysState(10);
}
