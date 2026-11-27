#include "types.h"
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 func_02025fb4(void);
s32 EventScript_OpWaitCurrentEffectPlayback(u8 *self) {
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    switch (func_02025fb4()) {
    default: return 0x10;
    case 0:
        *(void **)(self + 0x1c) = (void *)func_02025fb4;
        return 0x15;
    }
}
