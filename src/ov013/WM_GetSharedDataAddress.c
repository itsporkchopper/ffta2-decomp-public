#include "types.h"

extern u32 WmGetSharedDataAddress(void *a, u32 v, u32 base, u32 n);

#pragma opt_propagation off
u32 WM_GetSharedDataAddress(void *dataSharingInfo, u16 *dataSet, u32 bitIndex)
{
    u32 firstBitmap = dataSet[0];
    u32 secondBitmap = dataSet[1];
    u32 one = 1;

    if (dataSharingInfo == 0) {
        return 0;
    }
    if (dataSet == 0) {
        return 0;
    }
    if (!(firstBitmap & (one << bitIndex))) {
        return 0;
    }
    if (!(secondBitmap & (one << bitIndex))) {
        return 0;
    }
    return WmGetSharedDataAddress(dataSharingInfo, firstBitmap, (u32)dataSet + 4, bitIndex);
}
#pragma opt_propagation reset
