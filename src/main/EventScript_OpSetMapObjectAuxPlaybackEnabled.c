#include "event_script_opcode.h"
extern void Battle_SetAllMapObjectAuxPlaybackEnabled(u32 enabled);
s32 EventScript_OpSetMapObjectAuxPlaybackEnabled(EventScriptContext *scriptContext, u8 *command) { Battle_SetAllMapObjectAuxPlaybackEnabled(command[2] != 0); return 0x10; }
