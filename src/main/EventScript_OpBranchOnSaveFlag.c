#include "event_script_context.h"
extern u32 SaveData_GetFlag(u32 flagIndex);
s32 EventScript_OpBranchOnSaveFlag(EventScriptContext *opcodeContext, u8 *command) {
    u32 flagOperand = (u16)(command[2] | (command[3] << 8));
    s32 wantedFlagValue = ((s32)flagOperand >> 15) & 1;
    wantedFlagValue = wantedFlagValue != 0;
    if (wantedFlagValue == SaveData_GetFlag((u16)(flagOperand & 0x7fff))) {
        opcodeContext->commandOffset += (s16)(command[4] | (command[5] << 8));
    }
    return 0x10;
}
