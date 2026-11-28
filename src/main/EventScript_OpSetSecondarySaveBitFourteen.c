#include "event_script_opcode.h"
extern u32 *SaveData_GetSecondaryBlockThunk(void);
s32 EventScript_OpSetSecondarySaveBitFourteen(EventScriptContext *self, u8 *cmd) {
    u32 *p = SaveData_GetSecondaryBlockThunk();
    *p |= 0x4000;
    return 0x10;
}
