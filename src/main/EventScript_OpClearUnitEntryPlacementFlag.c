#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 selector);
s32 EventScript_OpClearUnitEntryPlacementFlag(EventScriptContext *self, u8 *cmd) {
    u16 *unit = (u16 *)Unit_ResolveSelector(cmd[2]);
    if (unit != 0) unit[5] &= ~0x800;
    return 0x10;
}
