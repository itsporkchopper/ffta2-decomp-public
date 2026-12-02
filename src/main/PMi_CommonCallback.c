#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 sleepAckReceived;
    u32 f8;
    u8 pad[0x18];
    u32 *f24;
} PowerManagementState;

typedef struct {
    u16 *valueOut;
    u32 pad;
} PowerRegisterOutputSlot;

typedef struct {
    u16 received;
    u8 pad[6];
} PowerRegisterResultSlot;

extern PowerManagementState gPowerManagementState;
extern PowerRegisterOutputSlot gPowerRegisterOutputBufferView[];
extern PowerRegisterResultSlot gPowerRegisterResults[];
extern void PMi_CallCallbackAndUnlock(u32);

void PMi_CommonCallback(u32 a, u32 data, u32 c)
{
    u32 command;
    u16 value;
    u8 registerByte;
    if (c != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    command = (u16)((data & 0x7f00) >> 8);
    value = (u16)(data & 0xff);
    if (command >= 0x70 && command <= 0x74) {
        command -= 0x70;
        registerByte = value;
        if (gPowerRegisterOutputBufferView[command].valueOut != 0) {
            *gPowerRegisterOutputBufferView[command].valueOut = registerByte;
        }
        gPowerRegisterResults[command].received = 1;
        value = 0;
    } else if (command == 0x60) {
        gPowerManagementState.sleepAckReceived = 1;
    } else if (command == 0x62) {
        gPowerManagementState.f8 = 1;
    } else if (command == 0x67) {
        if (gPowerManagementState.f24 != 0) {
            *gPowerManagementState.f24 = value;
        }
        value = 0;
    }
    PMi_CallCallbackAndUnlock(value);
}
