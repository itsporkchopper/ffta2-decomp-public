#include "event_script_opcode.h"
extern s32 EventScript_QueryUnitOrSceneCondition(u16 a, u16 b, u32 c);
s32 EventScript_OpBranchOnUnitOrSceneCondition(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    if (EventScript_QueryUnitOrSceneCondition(command[2] | (command[3] << 8), command[4] | (command[5] << 8), command[6]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(command[7] | (command[8] << 8));
    }
    return 0x10;
}
