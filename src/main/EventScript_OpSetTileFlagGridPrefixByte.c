#include "event_script_opcode.h"
extern void SaveData_SetTileFlagGridPrefixByte(u32 prefixIndex, u32 prefixMessageOffset);
s32 EventScript_OpSetTileFlagGridPrefixByte(EventScriptContext *scriptContext, u8 *command) { SaveData_SetTileFlagGridPrefixByte(command[2], command[3]); return 0x10; }
