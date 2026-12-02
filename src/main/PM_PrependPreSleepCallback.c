#include "types.h"

extern u32 gPowerPreSleepCallbacks;
extern void PMi_PrependList(u32 *, u32);

void PM_PrependPreSleepCallback(u32 callback)
{
    PMi_PrependList(&gPowerPreSleepCallbacks, callback);
}
