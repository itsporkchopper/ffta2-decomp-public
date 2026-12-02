#include "event_script_context.h"
extern s32 Unit_ResolveSelector(s32 selector);
s32 EventScript_OpWaitUnitActorQueue(EventScriptContext *opcodeContext, u8 *cmd) {
    opcodeContext->waitValue = Unit_ResolveSelector(cmd[2]);
    return 0x1c;
}
