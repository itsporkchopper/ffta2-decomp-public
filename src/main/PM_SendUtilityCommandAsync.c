#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 callback;
    u32 callbackArg;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern s32 PMi_Lock(void);
extern void PMi_SendPxiData(u32);

u32 PM_SendUtilityCommandAsync(u32 command, u32 callback, u32 callbackArg)
{
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPowerManagementState.callback = callback;
    gPowerManagementState.callbackArg = callbackArg;
    PMi_SendPxiData(((command >> 16) & 0xff) | 0x6300 | 0x2000000);
    PMi_SendPxiData(0x1010000 | (u16)command);
    return 0;
}
