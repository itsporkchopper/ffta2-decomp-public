#include "types.h"
extern u8 gPowerPreSleepCallbacks[];
extern u32 PMi_DeleteList(u8 *, u32);
u32 PM_DeletePreSleepCallback(u32 a) {
    return PMi_DeleteList(gPowerPreSleepCallbacks, a);
}
