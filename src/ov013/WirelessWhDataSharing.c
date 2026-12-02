#include "types.h"

extern u8 gWhDataSharingInfo[];
extern u8 gWirelessSharedDataSet[];

extern s32 WM_GetSharedDataAddress(void *a, void *b, u32 n);
extern s32 WM_StepDataSharing(void *dataSharingInfo, s32 sendData, void *dataSet);
extern void WH_SetError(s32 a);

s32 WH_GetSharedDataAdr(u32 i)
{
    return WM_GetSharedDataAddress(gWhDataSharingInfo, gWirelessSharedDataSet, i);
}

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
