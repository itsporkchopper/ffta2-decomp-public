#include "event_script_opcode.h"
extern s32 Battle_CountUnitMatches(s32 matchMask, s32 excludeKoUnits, s32 excludeKoOrFlag0x9Or0xbUnits, s32 excludeFlag2Units);
extern void SaveData_SetByteVariable(u32 variableIndex, u32 value);
s32 EventScript_StoreMatchingUnitCount(EventScriptContext *self, u8 *cmd) {
    u32 variableIndex = (u16)(cmd[2] | (cmd[3] << 8));
    SaveData_SetByteVariable(variableIndex, Battle_CountUnitMatches(1, 1, 1, 1) & 0xff);
    return 0x10;
}
