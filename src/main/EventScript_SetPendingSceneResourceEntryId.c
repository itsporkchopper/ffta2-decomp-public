#include "types.h"
typedef struct { u8 p0[0x14]; u32 f14; u32 f18; u32 f1c; u32 f20; u32 pad24; u32 flags; u8 p2c[6]; u16 pendingSceneResourceEntryId; u8 p34[2]; u8 f36; u8 p37[6]; u8 f3d; } EventScriptPendingResourceStatePrefixView;
extern EventScriptPendingResourceStatePrefixView gEventScriptState;
void EventScript_SetPendingSceneResourceEntryId(u16 pendingSceneResourceEntryId) { gEventScriptState.pendingSceneResourceEntryId = pendingSceneResourceEntryId; }
