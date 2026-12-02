#include "ability_data.h"
#include "battle_context.h"

extern u32 MapCursor_GetMode(void);
extern void MapCursor_SetModeForAbility(u32 inputPolicyUnit, u32 abilityId, u32 requestedMode);
extern void Battle_SetUnitSelectionEnabled(u32 enabled);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_RefreshAbilityTargetHighlights(BattleContext *battleContext, s32 actingUnit, s32 weaponId, s32 abilityId, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, s32 tileListFlags);
extern u32 Battle_RunUnitCommandSelection(void *choiceConfiguration, void *selectionOut, u32 waitContext);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 unit, u32 requestUnitSelection);
extern u32 Battle_ConfirmAbilityTargetWithCamera(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, u32 unitActor, void *abilitySelection, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate, u32 forceBasicDirectionSelection, u16 footprintTargetMode, u32 inputPolicyUnit);

#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u32 w[4]; u32 choiceKind : 6; u32 mid : 18; u32 targetTileX : 4; u32 targetTileY : 4; } BattleAbilityChoiceConfiguration;
typedef struct { u8 targetTileX; u8 targetTileY; u8 pad[2]; u32 selectedUnit; } BattleAbilityChoiceTargetOutputView;
typedef struct { u8 pad[0x30]; s16 worldX; s16 pad2; s16 worldZ; } UnitActorWorldPositionPrefixView;

static inline s32 nz(u32 selectionCode){ switch (selectionCode) { default: return 1; case 0x10000001: return 0; } }

u32 Battle_RunAbilityChoiceTargetSelection(BattleAbilityChoiceTargetOutputView *targetSelectionOut, BattleContext *battleContext, u32 actingUnit, UnitActorWorldPositionPrefixView *unitActor, u32 *abilitySelection, BattleAbilityChoiceConfiguration *choiceConfigurationSource, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate)
{
    BattleAbilityChoiceConfiguration choiceConfiguration;
    u32 primaryWeapon;
    u32 savedCursorMode;
    u32 choiceResult[4];
    u32 selectionRestoreGate;

    savedCursorMode = MapCursor_GetMode();
    AbilityData_GetRecord((u16)*abilitySelection);
    battleContext->battleFlags &= ~1;
    selectionRestoreGate = battleContext->battleFlags != 0;

    for (;;) {
        MapCursor_SetModeForAbility(actingUnit, (u16)*abilitySelection, 4);
        Battle_SetUnitSelectionEnabled(0);
        primaryWeapon = Unit_GetNthWeapon(actingUnit, 0);
        if (Battle_RefreshAbilityTargetHighlights(battleContext, actingUnit, primaryWeapon, (u16)*abilitySelection, (u8)(unitActor->worldX / 32), (u8)(unitActor->worldZ / 32), (s8)targetTileX, (s8)targetTileY, 1) == 0) {
            Battle_SetUnitSelectionEnabled(selectionRestoreGate);
            MapCursor_SetModeForAbility(actingUnit, (u16)*abilitySelection, savedCursorMode);
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            return 0;
        }
        choiceConfiguration = *choiceConfigurationSource;
        choiceConfiguration.choiceKind = 0xb;
        choiceConfiguration.targetTileX = targetTileX;
        choiceConfiguration.targetTileY = targetTileY;
        Battle_RunUnitCommandSelection(&choiceConfiguration, choiceResult, (u32)battleContext->task);
        Battle_SetUnitSelectionEnabled(selectionRestoreGate);
        targetSelectionOut->selectedUnit = choiceResult[3];
        targetSelectionOut->targetTileX = targetTileX;
        targetSelectionOut->targetTileY = targetTileY;
        Battle_SetUnitSelectionEnabled(selectionRestoreGate);
        MapCursor_SetModeForAbility(actingUnit, (u16)*abilitySelection, savedCursorMode);
        if (!nz(choiceResult[0])) {
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            return 0;
        }
        if (Battle_ConfirmAbilityTargetWithCamera((u32)targetSelectionOut, battleContext, actingUnit, (u32)unitActor, choiceResult, targetTileX, targetTileY, restoreHoveredUnitWindowGate, 0, 0, actingUnit) != 0) return 1;
    }
}
