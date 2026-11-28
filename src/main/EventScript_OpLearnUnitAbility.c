#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 a);
extern s32 Unit_GetProperty(u8 *p, s32 a);
extern s32 UnitType_FindForAbility(u32 a, u32 b, u32 c);
extern void Unit_LearnAbility(u8 *p, u32 a, u32 b, u32 c);
s32 EventScript_OpLearnUnitAbility(EventScriptContext *self, u8 *cmd) {
    u8 *p = Unit_ResolveSelector(cmd[2]);
    u16 idw = cmd[3] | (cmd[4] << 8);
    u32 id = idw;
    u32 kind = 0;
    u32 v = 0;
    if (id >= 0x336 && id <= 0x336 + 0x1c) {
        kind = 1;
    } else if (id >= 0x353 && id <= 0x353 + 0x27) {
        kind = 2;
    }
    if (kind == 0) {
        s32 a = Unit_GetProperty(p, 5);
        s32 b = Unit_GetProperty(p, 4);
        v = UnitType_FindForAbility(a & 0xff, b & 0xff, id);
        if (v == 0xff) return 0x10;
    }
    Unit_LearnAbility(p, (u16)(v | 0xf000), id, kind);
    return 0x10;
}
