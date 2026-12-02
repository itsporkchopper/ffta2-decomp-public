#include "event_script_opcode.h"
extern void *Unit_ResolveSelector(s32 selector);
extern void EventScript_SetUnitAlphaFactorLocked(void *unit, s32 locked);
s32 EventScript_OpSetUnitAlphaFactorLocked(EventScriptContext *self, u8 *cmd) {
    EventScript_SetUnitAlphaFactorLocked(Unit_ResolveSelector(cmd[2]), cmd[3] != 0);
    return 0x10;
}
