#include "event_script_runtime_state.h"
s32 EventScript_GetPartyMenuRosterCopyComplete(void) { return ((volatile EventScriptSceneControlFlags *)&gEventScriptState.sceneControlFlags)->signedBits.partyMenuRosterCopyComplete; }
