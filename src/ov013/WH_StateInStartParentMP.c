#include "types.h"

extern u32 sSysState;
extern u32 gWhSendBufferSize;
extern u32 gWhRecvBufferSize;
extern u8 gWhRecvBuffer[];
extern u8 gWhSendBuffer[];
extern void WH_StateOutStartParentMP(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_StartMP(void *f, void *a, u32 b, void *c, u32 d, s32 e);

s32 WH_StateInStartParentMP(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(4);
    r = WM_StartMP(WH_StateOutStartParentMP, gWhRecvBuffer, (u16)gWhRecvBufferSize, gWhSendBuffer, (u16)gWhSendBufferSize, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
