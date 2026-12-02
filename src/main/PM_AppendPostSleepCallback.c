#include "types.h"
extern u8 gPowerPostSleepCallbacks[];
extern u32 PMi_AppendList(u8 *, u32);
u32 PM_AppendPostSleepCallback(u32 callback) {
    return PMi_AppendList(gPowerPostSleepCallbacks, callback);
}
