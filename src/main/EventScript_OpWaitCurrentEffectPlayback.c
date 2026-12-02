#include "event_script_context.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern BOOL Efx_PollCurrentPlaybackComplete(void);
s32 EventScript_OpWaitCurrentEffectPlayback(EventScriptContext *opcodeContext, u8 *command) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    switch (Efx_PollCurrentPlaybackComplete()) {
    default: return 0x10;
    case 0:
        opcodeContext->waitPredicate = Efx_PollCurrentPlaybackComplete;
        return 0x15;
    }
}
