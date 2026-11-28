#include "event_script_opcode.h"
extern s32 Battle_CountUnitMatches(s32 a, s32 b, s32 c, s32 d);
extern void SaveData_SetByteVariable(u32 a, u32 b);
s32 EventScript_StoreMatchingUnitCount(EventScriptContext *self, u8 *cmd) {
    u32 v = (u16)(cmd[2] | (cmd[3] << 8));
    SaveData_SetByteVariable(v, Battle_CountUnitMatches(1, 1, 1, 1) & 0xff);
    return 0x10;
}
