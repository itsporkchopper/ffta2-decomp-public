#include "types.h"
extern void EventScript_SetOverlayLoadHandshakeState(u32 a);
s32 EventScript_OpBeginOverlayLoadHandshakeAndWait(void) {
    EventScript_SetOverlayLoadHandshakeState(1);
    return 0x18;
}
