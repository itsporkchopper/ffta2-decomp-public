#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_SetIndCallback(void *f);
extern void WH_IndicateHandler(void);

void WH_StateOutInitialize(u8 *a)
{
    s32 r;
    r = *(u16 *)(a + 2);
    if (r != 0) {
        WH_SetError(r);
        WH_ChangeSysState(10);
        return;
    }
    r = WM_SetIndCallback(WH_IndicateHandler);
    if (r != 0) {
        WH_SetError(r);
        WH_ChangeSysState(10);
        return;
    }
    WH_ChangeSysState(1);
}
