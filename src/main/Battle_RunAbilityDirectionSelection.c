#include "task.h"
#include "pad.h"
#include "unit_actor.h"
#include "ability_data.h"
#include "battle_context.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "save_data.h"
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u8 Unit_GetDirection(u32 unit);
extern void UnitActor_GetAnimationId(u8 *actor);
extern u8 MapCursor_GetMode(void);
extern void BattleVisual_LoadDirectionCursorFrame(void *frameRuntimeOut, u32 waitTask);
extern u32 Unit_UsesFixedSpriteFacing(u32 unit);
extern void MapCursor_SetModeForAbility(u32 inputPolicyUnit, u32 abilityId, u32 requestedMode);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern u32 Battle_RefreshAbilityTargetHighlights(BattleContext *battleContext, u32 actingUnit, u32 weaponId, u32 abilityId, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY, u32 i);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 unit);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern u32 Dir_FromDelta(s32 deltaX, s32 deltaY);

extern u32 Battle_ApplyDirectionTouchInput(u32 fallbackInputMask, u8 *unitActor, u8 *requestedDirectionOut, u8 *touchAnchorDirectionInOut);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void UnitActor_QueueTurnByUnit(u32 unit, u32 direction, u32 delaySteps);
extern void UiTextPanel_HideGroup(u32 groupSelector);
extern u32 Battle_TestAbilityTargetArea(BattleContext *battleContext, u32 actingUnit, u32 weaponId, u32 abilityId, u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 tileListFlags, u32 j, u32 useAdjacentTargetCheck, u32 *targetTileHasNoActorOut);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, u8 *unitActor, u32 *abilitySelection, u32 choiceConfiguration, u32 targetTileX, u32 targetTileY, u32 restoreHoveredUnitWindowGate, u32 forceBasicDirectionSelection, u32 targetTileEmpty, u32 footprintTargetMode, u32 inputPolicyUnit);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(u32 enabled);
extern void SpriteFrame_FreeRuntimeAndClear(void *frameRuntimeStorage);

typedef struct { s8 x; s8 y; } AbilityDirectionTileOffset;
typedef struct { AbilityDirectionTileOffset byDirection[4]; } AbilityDirectionTileOffsetTable;
extern const AbilityDirectionTileOffsetTable gBattleAbilityDirectionTileOffsets;

typedef struct { u32 frameRuntime; s16 screenX; s16 screenY; s16 projectedDepth; u8 selectedDirection; u8 pad; u32 w; } AbilityDirectionCursorStateView;
typedef struct { u8 pad[0x18]; u8 targetTileX; u8 targetTileY; } QueuedAbilityTargetTileView;

#define PX (abilityDirectionActorPosition->worldX / 32)
#define PY (abilityDirectionActorPosition->worldZ / 32)

u32 Battle_RunAbilityDirectionSelection(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, u32 *abilitySelection, u32 choiceConfiguration, u32 forceBasicDirectionSelection, u32 inputPolicyUnit)
{
    AbilityDirectionCursorStateView directionCursor;
    AbilityDirectionTileOffsetTable directionOffsets;
    u32 targetTileEmpty;
    u8 requestedDirection;
    u8 touchAnchorDirection;
    u32 choiceConfigurationAddress;
    u8 initialDirection;
    u8 savedCursorMode;
    u32 touchInputMask;
    UnitActor *abilityDirectionActorPosition;
    u32 r6;
    u32 primaryWeaponId;
    u32 automaticDirection;
    u32 directionOffsetIndex;

    directionOffsets = gBattleAbilityDirectionTileOffsets;
    switch (AbilityData_GetRecord((u16)*abilitySelection)->areaKind) {
    case 0x10:
    case 0x11:
        directionOffsetIndex = 0;
        goto lc;
    lb:
        directionOffsets.byDirection[directionOffsetIndex].x *= 2;
        directionOffsets.byDirection[directionOffsetIndex].y *= 2;
        directionOffsetIndex++;
    lc:
        if (directionOffsetIndex < 4) goto lb;
    }
    MI_CpuFill8(&directionCursor, 0, 0x10);
    abilityDirectionActorPosition = (UnitActor *)UnitActor_FindByUnit((u32)&battleContext->actorManager, actingUnit);
    initialDirection = Unit_GetDirection(actingUnit);
    UnitActor_GetAnimationId((u8 *)abilityDirectionActorPosition);
    savedCursorMode = MapCursor_GetMode();
    BattleVisual_LoadDirectionCursorFrame(&directionCursor, (u32)battleContext->task);
    if (Unit_UsesFixedSpriteFacing(actingUnit) == 0) battleContext->directionCursor = &directionCursor;
    {
        u16 projectedXBits = abilityDirectionActorPosition->unk_3c;
        u16 projectedYBits = abilityDirectionActorPosition->unk_3e;
        directionCursor.screenY = projectedYBits;
        directionCursor.screenX = projectedXBits;
    }
    directionCursor.projectedDepth = abilityDirectionActorPosition->unk_40;
    directionCursor.screenY -= 0x20;
    directionCursor.selectedDirection = initialDirection;
    requestedDirection = initialDirection;
    touchAnchorDirection = initialDirection;
    MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, 0);
    primaryWeaponId = forceBasicDirectionSelection ? 0 : Unit_GetNthWeapon(actingUnit, 0);
    if (Battle_RefreshAbilityTargetHighlights((u32)(u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[initialDirection].x + PX), (s8)(directionOffsets.byDirection[initialDirection].y + PY), 1) == 0) return 0;
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        Task_WaitForInputOrTimeout((TaskRecord *)battleContext->task, 8, 1, 0xa9, 0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        battleContext->task->yield(1);
    }
    choiceConfigurationAddress = choiceConfiguration;
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
            r6 = 0;
            automaticDirection = Dir_FromDelta((s8)(((QueuedAbilityTargetTileView *)battleContext->actionCommandQueue)->targetTileX - PX), (s8)(((QueuedAbilityTargetTileView *)battleContext->actionCommandQueue)->targetTileY - PY));
            if (automaticDirection != requestedDirection) requestedDirection = automaticDirection;
            else r6 = 1;
        } else {
            r6 = Pad_GetPressed();
            if ((r6 & 0xf0) == 0) touchInputMask = Battle_ApplyDirectionTouchInput(0, (u8 *)abilityDirectionActorPosition, &requestedDirection, &touchAnchorDirection);
            if (touchInputMask != 0) {
                r6 = touchInputMask;
                goto norm;
            }
            if (SaveData_GetMenuOptionFlags()->alternateDirectionKeyMapping == 0) {
norm:
                if (r6 & 0x20) requestedDirection = 1;
                else if (r6 & 0x10) requestedDirection = 2;
                else if (r6 & 0x40) requestedDirection = 3;
                else if (r6 & 0x80) requestedDirection = 0;
            } else {
                if (r6 & 0x20) requestedDirection = 0;
                else if (r6 & 0x10) requestedDirection = 3;
                else if (r6 & 0x40) requestedDirection = 1;
                else if (r6 & 0x80) requestedDirection = 2;
            }
        }
        if (directionCursor.selectedDirection != requestedDirection) {
            touchAnchorDirection = 0xff;
            directionCursor.selectedDirection = requestedDirection;
            Sound_PlayMenuEffect(6);
            UnitActor_QueueTurnByUnit(actingUnit, directionCursor.selectedDirection, 0);
            primaryWeaponId = forceBasicDirectionSelection ? 0 : Unit_GetNthWeapon(actingUnit, 0);
            Battle_RefreshAbilityTargetHighlights((u32)(u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1);
            if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) Task_WaitForInputOrTimeout((TaskRecord *)battleContext->task, 8, 1, 0xa9, 0);
        } else if (r6 & 2) {
            Sound_PlayMenuEffect(4);
            UnitActor_QueueTurnByUnit(actingUnit, initialDirection, 0);
            UiTextPanel_HideGroup(0);
            r6 = 0;
            goto out;
        } else if (r6 & 1) {
            primaryWeaponId = forceBasicDirectionSelection ? 0 : Unit_GetNthWeapon(actingUnit, 0);
            r6 = Battle_TestAbilityTargetArea((u32)(u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1, 0, forceBasicDirectionSelection, &targetTileEmpty);
            if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) r6 = 1;
            if (r6 == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                UiTextPanel_HideGroup(0);
                Sound_PlayMenuEffect(1);
                battleContext->directionCursor = 0;
                r6 = Battle_RunAbilityTargetSelectionByType(targetSelectionOut, (u32)battleContext, actingUnit, (u8 *)abilityDirectionActorPosition, abilitySelection, choiceConfigurationAddress, (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1, forceBasicDirectionSelection, targetTileEmpty, 0, inputPolicyUnit);
                if (r6 != 0) goto out;
                if (Unit_UsesFixedSpriteFacing(actingUnit) == 0) battleContext->directionCursor = &directionCursor;
                primaryWeaponId = forceBasicDirectionSelection ? 0 : Unit_GetNthWeapon(actingUnit, 0);
                Battle_RefreshAbilityTargetHighlights((u32)(u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1);
                if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) UiTextPanel_Show(0, 3, 0x23de, 0);
            }
        }
        battleContext->task->yield(1);
    }
out:
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    battleContext->directionCursor = 0;
    SpriteFrame_FreeRuntimeAndClear(&directionCursor);
    MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, savedCursorMode);
    return r6;
}

const AbilityDirectionTileOffsetTable gBattleAbilityDirectionTileOffsets = {{
    { 0, 1 },
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
}};
