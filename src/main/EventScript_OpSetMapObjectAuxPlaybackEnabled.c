#include "event_script_opcode.h"
extern void Battle_SetAllMapObjectAuxPlaybackEnabled(u32 a);
s32 EventScript_OpSetMapObjectAuxPlaybackEnabled(EventScriptContext *s, u8 *a) { Battle_SetAllMapObjectAuxPlaybackEnabled(a[2] != 0); return 0x10; }
