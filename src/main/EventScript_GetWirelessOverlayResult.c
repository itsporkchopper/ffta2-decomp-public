#include "types.h"
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; u32 f10; u32 p14[3]; u32 wirelessOverlayResult; u32 f24; s32 f28 ; u16 f2c; u16 f2e; u16 f30; u16 p32; u16 f34; u8 p36; u8 f37; u8 f38; u8 f39; u8 f3a; u8 f3b; u8 f3c; } EventScriptWirelessResultStatePrefixView;
extern EventScriptWirelessResultStatePrefixView gEventScriptState;
u32 EventScript_GetWirelessOverlayResult(void)
{
    return gEventScriptState.wirelessOverlayResult;
}
