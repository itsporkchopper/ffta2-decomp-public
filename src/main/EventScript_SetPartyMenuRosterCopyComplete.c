#include "event_script_runtime_state.h"
void EventScript_SetPartyMenuRosterCopyComplete(u8 copyComplete) { gEventScriptState.sceneControlFlags.bits.partyMenuRosterCopyComplete = copyComplete; }
