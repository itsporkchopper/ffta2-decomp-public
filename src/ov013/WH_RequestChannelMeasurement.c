#include "types.h"

extern u32 WM_MeasureChannel(void *a, s32 b, s32 c, u32 d, s32 e);

u32 WH_RequestChannelMeasurement(void *a, u32 d)
{
    return WM_MeasureChannel(a, 3, 0x11, d, 0x1e);
}
