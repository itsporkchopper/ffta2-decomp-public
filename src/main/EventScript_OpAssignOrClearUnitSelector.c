#include "event_script_opcode.h"
extern void Unit_AssignUnusedSelector(u32 a, u32 b);
extern void Unit_ClearAssignedSelector(u32 a);
s32 EventScript_OpAssignOrClearUnitSelector(EventScriptContext *self, u8 *p) {
    u32 b = p[3];
    u32 a = p[2];
    if (b != 0) Unit_AssignUnusedSelector(a, b);
    else Unit_ClearAssignedSelector(a);
    return 0x10;
}
