#pragma opt_propagation off
#include "types.h"

extern u32 sSysState;
extern u8 gWhKeySetBuf[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_EndKeySharing(void *a);
extern s32 WH_StateInEndChildMP(void);

s32 func_ov013_02135498(void)
{
    s32 r;
    if (sSysState != 6) return 0;
    WH_ChangeSysState(3);
    r = WM_EndKeySharing(gWhKeySetBuf);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    r = WH_StateInEndChildMP() == 0 ? 0 : (r = 0, 1);
    return r;
}
