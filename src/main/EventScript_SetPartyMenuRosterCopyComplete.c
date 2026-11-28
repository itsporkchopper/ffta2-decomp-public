#include "types.h"
typedef struct { u32 pad[10]; u32 partyMenuRosterCopyComplete : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; } G;
extern G gEventScriptState;
void EventScript_SetPartyMenuRosterCopyComplete(u8 copyComplete) { gEventScriptState.partyMenuRosterCopyComplete = copyComplete; }
