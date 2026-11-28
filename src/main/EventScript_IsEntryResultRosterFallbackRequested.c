#include "types.h"
typedef struct { u8 p0[0x14]; u32 f14; u32 f18; u32 f1c; u32 f20; u32 pad24; u32 sceneControlFlags; u8 p2c[6]; u16 f32; u8 p34[2]; u8 f36; u8 p37[6]; u8 f3d; } EventScriptEntryResultStatePrefixView;
extern EventScriptEntryResultStatePrefixView gEventScriptState;
typedef struct { s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 entryResultRosterFallbackRequested : 1; } EventScriptSignedEntryResultFlagsView;
s32 EventScript_IsEntryResultRosterFallbackRequested(void) { return ((volatile EventScriptSignedEntryResultFlagsView *)&gEventScriptState.sceneControlFlags)->entryResultRosterFallbackRequested; }
