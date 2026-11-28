#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 a);
extern u8 *Unit_GetProperty(u8 *p, s32 a);
extern void Battle_ResetUnitAiProgramOverride(u8 *p);
extern void Battle_SetUnitAiProgramOverride(u8 *p, u32 a, u32 b);
static inline s32 isz(u8 *p) { return Unit_GetProperty(p, 6) == 0; }
s32 EventScript_OpSetUnitAiProgramOverride(EventScriptContext *self, u8 *cmd) {
    u8 *p = Unit_ResolveSelector(cmd[2]);
    s32 a = *(s8 *)(cmd + 3);
    s32 b = *(s8 *)(cmd + 4);
    if (isz(p)) {
        return 0x10;
    }
    if (a < 0 || b < 0) {
        Battle_ResetUnitAiProgramOverride(p);
    } else {
        Battle_SetUnitAiProgramOverride(p, a & 0xff, b & 0xff);
    }
    return 0x10;
}
