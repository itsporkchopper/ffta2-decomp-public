#include "event_script_opcode.h"
#include "unit.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern Unit *Unit_ResetTypeAndBaseProperties(Unit *unit);
s32 EventScript_OpResetUnitTypeAndBaseProperties(EventScriptContext *self, u8 *cmd) {
    Unit_ResetTypeAndBaseProperties((Unit *)Unit_ResolveSelector(cmd[2]));
    return 0x10;
}
