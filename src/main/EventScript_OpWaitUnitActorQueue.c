#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(s32 a);
s32 EventScript_OpWaitUnitActorQueue(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    *(s32 *)(self + 8) = Unit_ResolveSelector(cmd[2]);
    return 0x1c;
}
