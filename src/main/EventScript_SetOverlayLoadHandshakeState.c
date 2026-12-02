#include "event_script_runtime_state.h"
void EventScript_SetOverlayLoadHandshakeState(u16 handshakeState)
{
    gEventScriptState.overlayLoadHandshakeState = handshakeState;
}
