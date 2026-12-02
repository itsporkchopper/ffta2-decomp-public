#include "types.h"
#include "unit.h"
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 abilityId);
extern void MapCursor_SetMode(s32 mode);
static inline s32 chk(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}
void MapCursor_SetModeForAbility(s32 inputPolicyUnit, s32 abilityId, s32 requestedMode)
{
    if (chk(inputPolicyUnit) && Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0 && Ability_UsesMapObjectPlacementTargeting(abilityId) != 0) {
        MapCursor_SetMode(0);
        return;
    }
    MapCursor_SetMode(requestedMode);
}
