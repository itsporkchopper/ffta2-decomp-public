#include "types.h"

extern void WH_StateOutEndChild(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Reset(void);
extern s32 WM_Disconnect(void *callbackAddress, s32 aid);

s32 WH_StateInEndChild(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = WM_Disconnect(WH_StateOutEndChild, 0);
    if (r == 2) return 1;
    WH_SetError(r);
    WirelessManager_Reset();
    return 0;
}
