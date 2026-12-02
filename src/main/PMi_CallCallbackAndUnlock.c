#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 locked;
    void (*completionCallback)(u32, u32);
    u32 callbackArg;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;

void PMi_CallCallbackAndUnlock(u32 result)
{
    void (*completionCallback)(u32, u32) = gPowerManagementState.completionCallback;
    u32 wasLocked = gPowerManagementState.locked;
    u32 callbackArg = gPowerManagementState.callbackArg;
    if (wasLocked != 0) {
        gPowerManagementState.locked = 0;
    }
    if (completionCallback == 0) {
        return;
    }
    gPowerManagementState.completionCallback = 0;
    completionCallback(result, callbackArg);
}
