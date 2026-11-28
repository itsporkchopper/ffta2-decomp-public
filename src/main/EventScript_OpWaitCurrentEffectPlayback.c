#include "event_script_opcode.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 Efx_PollCurrentPlaybackComplete(void);
s32 EventScript_OpWaitCurrentEffectPlayback(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    switch (Efx_PollCurrentPlaybackComplete()) {
    default: return 0x10;
    case 0:
        *(void **)(self + 0x1c) = (void *)Efx_PollCurrentPlaybackComplete;
        return 0x15;
    }
}
