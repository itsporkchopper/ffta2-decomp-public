#include "types.h"

extern s32 WM_StepDataSharing(void *a, s32 b, void *c);
extern void WH_SetError(s32 a);
extern u8 gWhDataSharingInfo[];
extern u8 gWirelessSharedDataSet[];

s32 WirelessManager_StepDataSharing(s32 a)
{
    s32 r = WM_StepDataSharing(gWhDataSharingInfo, a, gWirelessSharedDataSet);
    if (r == 7) return 1;
    if (r == 5) {
        WH_SetError(r);
        return 0;
    }
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}
