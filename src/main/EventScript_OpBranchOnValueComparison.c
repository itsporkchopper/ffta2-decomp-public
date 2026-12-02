#include "event_script_context.h"
extern u32 EventScript_GetResult(void);
extern s32 EventScript_TestIntegerComparison(u32 x, u32 y, u32 comparison);
s32 EventScript_OpBranchOnValueComparison(EventScriptContext *opcodeContext, u8 *command) {
    u32 scriptResult = EventScript_GetResult();
    if (EventScript_TestIntegerComparison(scriptResult, command[2] | (command[3] << 8) | (command[4] << 16) | (command[5] << 24), command[6]) != 0) {
        opcodeContext->commandOffset += (s16)(command[7] | (command[8] << 8));
    }
    return 0x10;
}
