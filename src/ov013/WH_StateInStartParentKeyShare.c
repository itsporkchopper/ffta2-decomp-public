#include "types.h"

extern u8 gWhKeySetBuf[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_StartKeySharing(void *a, s32 b);

s32 WH_StateInStartParentKeyShare(void)
{
    s32 r;
    WH_ChangeSysState(6);
    r = WM_StartKeySharing(gWhKeySetBuf, 0xd);
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}
