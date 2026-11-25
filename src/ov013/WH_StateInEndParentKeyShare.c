#include "types.h"

extern u8 gWhKeySetBuf[];
extern void WH_SetError(s32 a);
extern s32 WM_EndKeySharing(void *a);
extern s32 WH_StateInEndParentMP(void);
extern void WirelessManager_Reset(void);

s32 WH_StateInEndParentKeyShare(void)
{
    s32 r = WM_EndKeySharing(gWhKeySetBuf);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    if (WH_StateInEndParentMP() != 0) return 1;
    WirelessManager_Reset();
    return 0;
}
