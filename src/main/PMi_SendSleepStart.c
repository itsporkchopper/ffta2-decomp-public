#include "types.h"

typedef struct {
    u8 pad0[4];
    vu32 sleepAckReceived;
    u32 f8;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern s32 PMi_Lock(void);
extern void PMi_SendPxiData(u32);
extern void PMi_SetLCDPower(u32, u32, u32, u32);

u32 PMi_SendSleepStart(u32 a, u32 b)
{
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPowerManagementState.sleepAckReceived = 0;
    PMi_SendPxiData(0x3006000);
    while (gPowerManagementState.sleepAckReceived == 0) {
    }
    gPowerManagementState.sleepAckReceived = 0;
    gPowerManagementState.f8 = 0;
    PMi_SetLCDPower(0, 2, 0, 1);
    PMi_SendPxiData((a & 0xff) | 0x6100 | 0x2000000);
    PMi_SendPxiData(0x1010000 | (u16)b);
    return 0;
}
