#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(s32 selector);
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(s32 unit);
s32 EventScript_OpSetSelectedUnitReadinessAboveOrderLeader(EventScriptContext *self, u8 *cmd) {
    Battle_SetCurrentUnitReadinessAboveOrderLeader(Unit_ResolveSelector(cmd[2]));
    return 0x10;
}
