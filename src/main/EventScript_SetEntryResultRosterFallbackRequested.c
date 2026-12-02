#include "event_script_runtime_state.h"
void EventScript_SetEntryResultRosterFallbackRequested(u32 fallbackRequested) { gEventScriptState.sceneControlFlags.bits.entryResultRosterFallbackRequested = fallbackRequested; }
