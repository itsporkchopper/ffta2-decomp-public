#include "event_script_opcode.h"
extern void Unit_AssignUnusedSelector(u32 assignedSelector, u32 unitSelector);
extern void Unit_ClearAssignedSelector(u32 assignedSelector);
s32 EventScript_OpAssignOrClearUnitSelector(EventScriptContext *self, u8 *command) {
    u32 unitSelector = command[3];
    u32 assignedSelector = command[2];
    if (unitSelector != 0) Unit_AssignUnusedSelector(assignedSelector, unitSelector);
    else Unit_ClearAssignedSelector(assignedSelector);
    return 0x10;
}
