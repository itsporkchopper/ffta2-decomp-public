#include "types.h"
extern u8 gPowerPostSleepCallbacks[];
extern u32 func_0200e990(u8 *, u32);
u32 func_0200ea7c(u32 a) {
    return func_0200e990(gPowerPostSleepCallbacks, a);
}
