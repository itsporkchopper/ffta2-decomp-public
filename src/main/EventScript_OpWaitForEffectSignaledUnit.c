#include "event_script_context.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 Unit_ResolveSelector(u32 selector);
s32 EventScript_OpWaitForEffectSignaledUnit(EventScriptContext *opcodeContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    if (command[2] == 0) opcodeContext->waitValue = -1; else opcodeContext->waitValue = Unit_ResolveSelector(command[2]);
    return 0x22;
}
