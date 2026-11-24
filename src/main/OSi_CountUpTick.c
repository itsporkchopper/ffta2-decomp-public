#include "types.h"
extern struct { u32 a; u32 b; u64 tick; } gOsTickState;
extern u32 OSi_EnterTimerCallback(u32, void *, u32);
extern u32 OSi_CountUpTick(void);
u32 OSi_CountUpTick(void) {
    gOsTickState.tick++;
    if (gOsTickState.b != 0) {
        *(vu16 *)0x04000102 = 0;
        *(vu16 *)0x04000100 = 0;
        *(vu16 *)0x04000102 = 0xc1;
        gOsTickState.b = 0;
    }
    return OSi_EnterTimerCallback(0, OSi_CountUpTick, 0);
}
