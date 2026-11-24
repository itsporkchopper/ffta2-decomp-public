#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18;
    void (*f1c)(u32, u32);
    u32 f20;
} T;

extern T gPowerManagementState;

void PMi_CallCallbackAndUnlock(u32 a)
{
    void (*cb)(u32, u32) = gPowerManagementState.f1c;
    u32 x = gPowerManagementState.f18;
    u32 y = gPowerManagementState.f20;
    if (x != 0) {
        gPowerManagementState.f18 = 0;
    }
    if (cb == 0) {
        return;
    }
    gPowerManagementState.f1c = 0;
    cb(a, y);
}
