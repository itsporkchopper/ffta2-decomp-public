#include "wireless_wh_system_state.h"
#include "types.h"

extern u16 gWhMyAid;
extern u16 gWhConnectBitmap;
extern void WH_StateOutStartParent(void);
extern void WH_SetError(s32 a);
extern s32 WM_StartParent(void *f);

s32 WH_StateInStartParent(void)
{
    s32 r;
    if (sSysState - 4 <= 2) return 1;
    r = WM_StartParent(WH_StateOutStartParent);
    if (r != 2) {
        WH_SetError(r);
        return 0;
    }
    gWhMyAid = 0;
    gWhConnectBitmap = 1;
    return 1;
}
