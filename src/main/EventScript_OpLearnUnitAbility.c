#include "event_script_opcode.h"
extern u8 *Unit_ResolveSelector(s32 selector);
extern s32 Unit_GetProperty(u8 *unit, s32 propertyId);
extern s32 UnitType_FindForAbility(u32 unitDataGroupId, u32 templateId, u32 abilityId);
extern void Unit_LearnAbility(u8 *unit, u32 k, u32 abilityId, u32 kind);
s32 EventScript_OpLearnUnitAbility(EventScriptContext *self, u8 *cmd) {
    u8 *unit = Unit_ResolveSelector(cmd[2]);
    u16 commandAbilityId = cmd[3] | (cmd[4] << 8);
    u32 abilityId = commandAbilityId;
    u32 kind = 0;
    u32 unitType = 0;
    if (abilityId >= 0x336 && abilityId <= 0x336 + 0x1c) {
        kind = 1;
    } else if (abilityId >= 0x353 && abilityId <= 0x353 + 0x27) {
        kind = 2;
    }
    if (kind == 0) {
        s32 unitDataGroupId = Unit_GetProperty(unit, 5);
        s32 templateId = Unit_GetProperty(unit, 4);
        unitType = UnitType_FindForAbility(unitDataGroupId & 0xff, templateId & 0xff, abilityId);
        if (unitType == 0xff) return 0x10;
    }
    Unit_LearnAbility(unit, (u16)(unitType | 0xf000), abilityId, kind);
    return 0x10;
}
