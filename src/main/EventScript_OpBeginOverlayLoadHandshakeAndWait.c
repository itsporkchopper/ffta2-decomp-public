#include "event_script_opcode.h"
extern void EventScript_SetOverlayLoadHandshakeState(u32 handshakeState);
s32 EventScript_OpBeginOverlayLoadHandshakeAndWait(EventScriptContext *context, u8 *command) {
    EventScript_SetOverlayLoadHandshakeState(1);
    return 0x18;
}
