#include "types.h"

typedef struct {
    u8 pad[0x10];
    u32 lcdOffTimestamp;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern u32 PMi_SetLED(u32);
extern u32 PMi_SetLEDAsync(u32, u32, u32);

u32 PMi_SetLCDPower(u32 a, u32 ledPattern, u32 c, u32 synchronous)
{
    if (a != 0) {
        if (a == 1) {
            if (c == 0) {
                if (*(u32 *)0x27ffc3c - gPowerManagementState.lcdOffTimestamp <= 7) {
                    return 0;
                }
            }
            if (ledPattern != 0) {
                if (synchronous != 0) {
                    PMi_SetLED(ledPattern);
                } else {
                    PMi_SetLEDAsync(ledPattern, 0, 0);
                }
            }
            *(vu16 *)0x4000304 |= 1;
        }
    } else {
        *(vu16 *)0x4000304 &= ~1;
        gPowerManagementState.lcdOffTimestamp = *(u32 *)0x27ffc3c;
        if (ledPattern != 0) {
            if (synchronous != 0) {
                PMi_SetLED(ledPattern);
            } else {
                PMi_SetLEDAsync(ledPattern, 0, 0);
            }
        }
    }
    return 1;
}
