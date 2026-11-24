#include "types.h"

extern u32 gPowerPreSleepCallbacks;
extern void func_0200e97c(u32 *, u32);

void func_0200ea64(u32 a)
{
    func_0200e97c(&gPowerPreSleepCallbacks, a);
}
