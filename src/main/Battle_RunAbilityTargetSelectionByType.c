#include "ability_data.h"

extern u32 Battle_RunAbilityChoiceTargetSelection(u32 targetSelectionOut, u32 battleContext, u32 actingUnit, u32 unitActor, u32 *abilitySelection, u32 choiceConfigurationSource, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate);
extern u32 Battle_RunTargetUnitAbilitySelection(u32 actionCommand, u32 battleContext, u32 originalActingUnit, u32 d, u32 *originalCommandSelection, u32 sourceChoiceConfiguration, u8 targetTileX, u8 targetTileY, u32 h);
extern u32 Battle_ConfirmAbilityTargetWithCamera(u32 targetSelectionOut, u32 battleContext, u32 actingUnit, u32 unitActor, u32 *abilitySelection, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate, u32 i, u16 footprintTargetMode, u32 inputPolicyUnit);

u32 Battle_RunAbilityTargetSelectionByType(u32 targetSelectionOut, u32 battleContext, u32 actingUnit, u32 unitActor, u32 *abilitySelection, u32 choiceConfiguration, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate, u32 forceBasicDirectionSelection, u32 targetTileHasNoActor, u16 footprintTargetMode, u32 inputPolicyUnit)
{
    if (forceBasicDirectionSelection == 0) {
        switch (AbilityData_GetRecord((u16)*abilitySelection)->unk_0f) {
        case 1:
            if (targetTileHasNoActor != 0) return Battle_RunAbilityChoiceTargetSelection(targetSelectionOut, battleContext, actingUnit, unitActor, abilitySelection, choiceConfiguration, targetTileX, targetTileY, restoreHoveredUnitWindowGate);
            break;
        case 10:
            return Battle_RunTargetUnitAbilitySelection(targetSelectionOut, battleContext, actingUnit, unitActor, abilitySelection, choiceConfiguration, targetTileX, targetTileY, restoreHoveredUnitWindowGate);
        }
    }
    return Battle_ConfirmAbilityTargetWithCamera(targetSelectionOut, battleContext, actingUnit, unitActor, abilitySelection, targetTileX, targetTileY, restoreHoveredUnitWindowGate, forceBasicDirectionSelection, footprintTargetMode, inputPolicyUnit);
}
