#include "battle_context.h"

extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern void Battle_CalculateAbilityTargetCameraPosition(s16 *cameraPositionOut, u32 actingUnit, u32 weaponId, u32 abilityId, u32 footprintTargetMode, u8 targetTileX, u8 targetTileY);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);
extern u32 Battle_RunAbilityTargetConfirmation(u32 targetSelectionOutput, u32 battleContext, u32 actingUnit, u32 actingActor, u32 *abilitySelection, u8 targetTileX, u8 targetTileY, u32 selectCursorUnitOnCancel, u32 forceBasicDirectionSelection, u32 footprintTargetMode, u32 inputPolicyUnit);
extern u32 Ability_PrefersTilePairTargetCamera(u32 abilityId);
extern u32 Ability_UsesMapObjectPlacementTargeting(u32 abilityId);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern void Map_CalculateTilePairViewOffset(s16 *viewOffsetOut, u32 sourceTileX, u32 sourceTileY, u32 destinationTileX, u8 destinationTileY);
extern void UnitActor_GetRenderPositionByUnit(u32 unit, s16 *renderPositionOut);
extern u32 MapCursor_GetMode(void);
extern void MapCursor_SetModeForAbility(u32 inputPolicyUnit, u32 abilityId, u32 requestedMode);
extern s32 Battle_GetCameraMoveState(void);


u32 Battle_ConfirmAbilityTargetWithCamera(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, u32 unitActor, u32 *abilitySelection, u8 targetTileX, u8 targetTileY, u32 restoreHoveredUnitWindowGate, u32 forceBasicDirectionSelection, u16 footprintTargetMode, u32 inputPolicyUnit)
{
    s16 savedViewX;
    s16 savedViewY;
    s16 cameraPosition[3];
    u8 tileX;
    u8 tileY;
    u32 confirmationResult;
    u32 savedCursorMode;

    Map_GetViewPosition(&savedViewX, &savedViewY);
    if (forceBasicDirectionSelection == 0) {
        u32 weaponId = Unit_GetNthWeapon(actingUnit, 0);
        Battle_CalculateAbilityTargetCameraPosition(cameraPosition, actingUnit, weaponId, (u16)*abilitySelection, footprintTargetMode, targetTileX, targetTileY);
        Battle_StartFourPointCameraMove(cameraPosition[0], cameraPosition[1], 0x10);
    }
    confirmationResult = Battle_RunAbilityTargetConfirmation(targetSelectionOut, (u32)battleContext, actingUnit, unitActor, abilitySelection, targetTileX, targetTileY, restoreHoveredUnitWindowGate, forceBasicDirectionSelection, footprintTargetMode, inputPolicyUnit);
    if (forceBasicDirectionSelection == 0) {
        if (confirmationResult == 0) {
            Battle_StartFourPointCameraMove(savedViewX, savedViewY, 0x10);
        } else if (Ability_PrefersTilePairTargetCamera((u16)*abilitySelection) != 0 && Ability_UsesMapObjectPlacementTargeting((u16)*abilitySelection) == 0) {
            Unit_GetTilePosition(actingUnit, &tileX, &tileY);
            Map_CalculateTilePairViewOffset(cameraPosition, tileX, tileY, targetTileX, targetTileY);
            Battle_StartFourPointCameraMove(cameraPosition[0], cameraPosition[1], 0x10);
        } else {
            UnitActor_GetRenderPositionByUnit(actingUnit, cameraPosition);
            Battle_StartFourPointCameraMove(cameraPosition[0] - 0x80, cameraPosition[1] - 0x78, 0x10);
        }
        savedCursorMode = MapCursor_GetMode();
        MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, 0);
        goto cond;
body:
        battleContext->task->yield(1);
cond:
        if (Battle_GetCameraMoveState() != 0) goto body;
        MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, savedCursorMode);
    }
    return confirmationResult;
}
