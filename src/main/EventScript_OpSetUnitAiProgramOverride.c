#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 selector);
extern u8 *Unit_GetProperty(u8 *unit, s32 propertyId);
extern void Battle_ResetUnitAiProgramOverride(u8 *unit);
extern void Battle_SetUnitAiProgramOverride(u8 *unit, u32 aiOverrideArgument1, u32 aiOverrideArgument2);
static inline s32 isz(u8 *unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpSetUnitAiProgramOverride(EventScriptContext *self, u8 *cmd) {
    u8 *unit = Unit_ResolveSelector(cmd[2]);
    s32 a = *(s8 *)(cmd + 3);
    s32 b = *(s8 *)(cmd + 4);
    if (isz(unit)) {
        return 0x10;
    }
    if (a < 0 || b < 0) {
        Battle_ResetUnitAiProgramOverride(unit);
    } else {
        Battle_SetUnitAiProgramOverride(unit, a & 0xff, b & 0xff);
    }
    return 0x10;
}
