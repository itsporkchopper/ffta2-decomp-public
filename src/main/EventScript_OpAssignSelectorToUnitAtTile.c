#include "event_script_opcode.h"
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern u8 *Battle_FindUnitAtTile(u32 tileX, u32 tileY);
extern s32 Unit_GetProperty(u8 *unit, s32 propertyId);
extern void Unit_AssignUnusedSelector(s32 assignedSelector, u32 unitSelector);
s32 EventScript_OpAssignSelectorToUnitAtTile(EventScriptContext *self, u8 *cmd) {
    u32 tileX = cmd[3];
    u32 tileY = cmd[4];
    u8 *unit;
    if (tileX >= 0xc4) tileX = SaveData_GetByteVariable(tileX);
    if (tileY >= 0xc4) tileY = SaveData_GetByteVariable(tileY);
    unit = Battle_FindUnitAtTile(tileX, tileY);
    if (unit != 0) {
        Unit_AssignUnusedSelector(cmd[2], (u8)(Unit_GetProperty(unit, 2) + 0x7f));
    }
    return 0x10;
}
