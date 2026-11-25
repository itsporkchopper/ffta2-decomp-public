#include "types.h"

extern u32 sSysState;
extern u8 gWhBssDesc[];
extern void WH_StateOutStartChild(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_StartConnectEx(void *f, void *d, s32 a, s32 b, s32 c);

s32 WH_StateInStartChild(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(3);
    r = WM_StartConnectEx(WH_StateOutStartChild, gWhBssDesc, 0, 1, 0);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
