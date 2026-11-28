#include "event_script_opcode.h"
extern u32 SaveData_GetFlag(u32 a);
s32 EventScript_OpBranchOnSaveFlag(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    u32 v = (u16)(command[2] | (command[3] << 8));
    s32 flag = ((s32)v >> 15) & 1;
    flag = flag != 0;
    if (flag == SaveData_GetFlag((u16)(v & 0x7fff))) {
        *(s32 *)(self + 0x10) += (s16)(command[4] | (command[5] << 8));
    }
    return 0x10;
}
