#include "wireless_wh_parent_param.h"

extern void WH_StateOutSetParentParam(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_SetParentParameter(void *callbackAddress, void *parentParameter);

s32 WH_StateInSetParentParam(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = WM_SetParentParameter(WH_StateOutSetParentParam, &gWhParentParam);
    if (r == 2) return 1;
    WH_SetError(r);
    WH_ChangeSysState(9);
    return 0;
}
