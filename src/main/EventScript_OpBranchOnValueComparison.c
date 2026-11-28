#include "event_script_opcode.h"
extern u32 EventScript_GetResult(void);
extern s32 EventScript_TestIntegerComparison(u32 h, u32 a, u32 b);
s32 EventScript_OpBranchOnValueComparison(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    u32 h = EventScript_GetResult();
    if (EventScript_TestIntegerComparison(h, command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24), command[6]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(command[7] | (command[8] << 8));
    }
    return 0x10;
}
