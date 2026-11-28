#include "event_script_opcode.h"
extern void SaveData_SetTileFlagGridPrefixByte(u32 a, u32 b);
s32 EventScript_OpSetTileFlagGridPrefixByte(EventScriptContext *s, u8 *a) { SaveData_SetTileFlagGridPrefixByte(a[2], a[3]); return 0x10; }
