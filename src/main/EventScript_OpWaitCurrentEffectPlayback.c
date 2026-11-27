#include "types.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 Efx_PollCurrentPlaybackComplete(void);
s32 EventScript_OpWaitCurrentEffectPlayback(u8 *self) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    switch (Efx_PollCurrentPlaybackComplete()) {
    default: return 0x10;
    case 0:
        *(void **)(self + 0x1c) = (void *)Efx_PollCurrentPlaybackComplete;
        return 0x15;
    }
}
