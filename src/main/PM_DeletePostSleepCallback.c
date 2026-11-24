#include "types.h"
extern u8 gPowerPostSleepCallbacks[];
extern u32 PMi_DeleteList(u8 *, u32);
u32 PM_DeletePostSleepCallback(u32 a) {
    return PMi_DeleteList(gPowerPostSleepCallbacks, a);
}
