#include "types.h"

extern u32 gPowerPreSleepCallbacks;
extern void PMi_AppendList(u32 *, u32);

void PM_AppendPreSleepCallback(u32 a)
{
    PMi_AppendList(&gPowerPreSleepCallbacks, a);
}
