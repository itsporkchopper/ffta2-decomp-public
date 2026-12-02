#include "types.h"

typedef struct {
    u16 received;
    u16 pad;
    u32 valueOut;
} PowerRegisterSlot;

typedef struct {
    u8 pad0[0x1c];
    u32 completionCallback;
    u32 callbackArg;
    u8 pad24[0x1c];
    PowerRegisterSlot r[32];
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern s32 PMi_Lock(void);
extern void PMi_SendPxiData(u32);

u32 PMi_ReadRegisterAsync(u32 registerIndex, u32 valueOut, u32 completionCallback, u32 callbackArg)
{
    u32 packetWord;
    if (PMi_Lock() == 0) {
        return 1;
    }
    packetWord = (registerIndex & 0xff) | 0x6500;
    gPowerManagementState.completionCallback = completionCallback;
    gPowerManagementState.callbackArg = callbackArg;
    gPowerManagementState.r[registerIndex].received = 0;
    gPowerManagementState.r[registerIndex].valueOut = valueOut;
    PMi_SendPxiData(packetWord | 0x3000000);
    return 0;
}
