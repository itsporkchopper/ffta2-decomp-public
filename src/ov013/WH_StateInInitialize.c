#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_Initialize(void *workBuffer, void *callbackAddress, s32 dmaChannel);
extern void WH_StateOutInitialize(void);
extern u8 gWirelessWmWorkStorage[];

s32 WH_StateInInitialize(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = WM_Initialize(gWirelessWmWorkStorage, WH_StateOutInitialize, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    WH_ChangeSysState(10);
    return 0;
}
