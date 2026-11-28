#include "types.h"
typedef struct { u32 pad[10]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 entryResultRosterFallbackRequested : 1; } EventScriptEntryResultFlagsStatePrefixView;
extern EventScriptEntryResultFlagsStatePrefixView gEventScriptState;
void EventScript_SetEntryResultRosterFallbackRequested(u32 fallbackRequested) { gEventScriptState.entryResultRosterFallbackRequested = fallbackRequested; }
