#include "event_script_context.h"
extern s32 EventScript_QueryUnitOrSceneCondition(u16 a, u16 itemId, u32 conditionKind);
s32 EventScript_OpBranchOnUnitOrSceneCondition(EventScriptContext *opcodeContext, u8 *command) {
    if (EventScript_QueryUnitOrSceneCondition(command[2] | (command[3] << 8), command[4] | (command[5] << 8), command[6]) != 0) {
        opcodeContext->commandOffset += (s16)(command[7] | (command[8] << 8));
    }
    return 0x10;
}
