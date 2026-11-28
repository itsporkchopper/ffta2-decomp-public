#include "event_script_opcode.h"
extern u32 SaveData_GetByteVariable(u32 a);
extern u8 *Battle_FindUnitAtTile(u32 a, u32 b);
extern s32 Unit_GetProperty(u8 *p, s32 a);
extern void Unit_AssignUnusedSelector(s32 a, u32 b);
s32 EventScript_OpAssignSelectorToUnitAtTile(EventScriptContext *self, u8 *cmd) {
    u32 a = cmd[3];
    u32 b = cmd[4];
    u8 *p;
    if (a >= 0xc4) a = SaveData_GetByteVariable(a);
    if (b >= 0xc4) b = SaveData_GetByteVariable(b);
    p = Battle_FindUnitAtTile(a, b);
    if (p != 0) {
        Unit_AssignUnusedSelector(cmd[2], (u8)(Unit_GetProperty(p, 2) + 0x7f));
    }
    return 0x10;
}
