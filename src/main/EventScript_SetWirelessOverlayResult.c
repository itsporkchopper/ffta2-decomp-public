#include "types.h"
typedef struct { u8 p0[0x14]; u32 f14; u32 f18; u32 f1c; u32 wirelessOverlayResult; u32 pad24; u32 flags; u8 p2c[6]; u16 f32; u8 p34[2]; u8 f36; u8 p37[6]; u8 f3d; } EventScriptWirelessResultStatePrefixView;
extern EventScriptWirelessResultStatePrefixView gEventScriptState;
void EventScript_SetWirelessOverlayResult(u32 wirelessOverlayResult) { gEventScriptState.wirelessOverlayResult = wirelessOverlayResult; }
