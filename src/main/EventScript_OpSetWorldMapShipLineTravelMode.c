#include "event_script_opcode.h"
extern void EventScript_SetWorldMapShipLineTravelMode(u32 a);
s32 EventScript_OpSetWorldMapShipLineTravelMode(EventScriptContext *s, u8 *a) { EventScript_SetWorldMapShipLineTravelMode(a[2]); return 0x10; }
