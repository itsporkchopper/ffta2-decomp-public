#include "types.h"
extern u8 gPowerPostSleepCallbacks[];
extern u32 func_0200e9dc(u8 *, u32);
u32 func_0200eaac(u32 a) {
    return func_0200e9dc(gPowerPostSleepCallbacks, a);
}
