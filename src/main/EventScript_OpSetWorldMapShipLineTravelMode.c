#include "event_script_opcode.h"
extern void EventScript_SetWorldMapShipLineTravelMode(u32 travelMode);
s32 EventScript_OpSetWorldMapShipLineTravelMode(EventScriptContext *scriptContext, u8 *command) { EventScript_SetWorldMapShipLineTravelMode(command[2]); return 0x10; }
