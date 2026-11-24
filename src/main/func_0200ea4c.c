#include "types.h"

extern u32 gPowerPreSleepCallbacks;
extern void func_0200e990(u32 *, u32);

void func_0200ea4c(u32 a)
{
    func_0200e990(&gPowerPreSleepCallbacks, a);
}
