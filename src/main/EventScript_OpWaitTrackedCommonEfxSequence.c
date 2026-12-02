#include "event_script_context.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 EventScript_PollTrackedCommonEfxSequence(u32 trackingKey);
s32 EventScript_OpWaitTrackedCommonEfxSequence(EventScriptContext *opcodeContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    if (EventScript_PollTrackedCommonEfxSequence(command[2]) != 0) return 0x10;
    opcodeContext->waitPredicate = EventScript_PollTrackedCommonEfxSequence;
    opcodeContext->waitValue = command[2];
    return 0x16;
}
