#include "types.h"
extern u8 gPowerPreSleepCallbacks[];
extern u32 func_0200e9dc(u8 *, u32);
u32 func_0200ea94(u32 a) {
    return func_0200e9dc(gPowerPreSleepCallbacks, a);
}
