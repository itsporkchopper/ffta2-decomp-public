#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 a);
s32 EventScript_OpClearUnitEntryPlacementFlag(EventScriptContext *self, u8 *cmd) {
    u16 *p = (u16 *)Unit_ResolveSelector(cmd[2]);
    if (p != 0) p[5] &= ~0x800;
    return 0x10;
}
