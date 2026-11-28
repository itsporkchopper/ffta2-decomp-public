#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 a);
extern u32 *Unit_GetProperty(u8 *p, s32 a);
s32 EventScript_OpSetUnitDisplacementBlockFlag(EventScriptContext *self, u8 *cmd) {
    u32 *p = Unit_GetProperty(Unit_ResolveSelector(cmd[2]), 1);
    if (p != 0) {
        if (cmd[3] != 0) {
            p[5] |= 0x4000;
        } else {
            p[5] &= ~0x4000;
        }
    }
    return 0x10;
}
