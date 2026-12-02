#include "task.h"
#include "pad.h"
#include "ability_data.h"
#include "battle_context.h"
typedef struct { u8 pad[0x30]; s16 worldX; u8 pad2[2]; s16 worldZ; } UnitActorPositionPrefixView;
typedef struct { u32 abilityId; u32 f4; u8 targetSelectionMode; u8 pad9[3]; u32 explicitTargetUnit; } AbilityTargetSelectionView;
typedef struct { u16 messageId; u8 b2; u8 pad2; u32 pad3; } UnitWindowSelectionDescriptor;
typedef struct { u16 pad : 3; u16 footprintTargetMode : 5; } FootprintTargetModeBitsView;
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern u8 MapCursor_GetMode(void);
extern s32 Battle_SetUnitSelectionEnabled(s32 enabled);
extern void Battle_DisableCursorHeightWindow(void);
extern s32 Unit_GetNthWeapon(s32 unit, s32 weaponIndex);
extern s32 Battle_RefreshAbilityTargetHighlights(u8 *battleContext, s32 actingUnit, s32 weaponId, u16 abilityId, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, s32 tileListFlags);
extern s32 Battle_CollectAbilityTargetUnits(u32 *targetUnitsOut, u8 *battleContext, s32 actingUnit, void *actingActor, AbilityTargetSelectionView *abilitySelection, u8 targetTileX, u8 targetTileY, s32 footprintTargetMode);
extern void UnitActor_SetPalettePulseEnabledForUnitArray(u32 *units, s32 unitCount, s32 enabled);
extern void Battle_SetUnitWindowSelection(s32 unit, s32 requestUnitSelection, s32 windowIndex, void *selectionDescriptor);
extern s32 Ability_HasBeyondUnitRelocationOperation(u16 abilityId);
extern void MapCursor_SetModeForAbility(s32 inputPolicyUnit, u16 abilityId, s32 requestedMode);
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
extern s32 UnitList_FindIndexAtTile(u32 *units, s32 unitCount, u32 x, u32 y);
extern s32 Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern void MapCursor_SetTilePosition(u8 x, u8 y);
extern s32 Battle_CalculateAbilityTargetPreview(u8 *battleContext, u16 abilityId, s32 actingUnit, s32 targetUnit, s16 *previewPercentOut, s16 *previewValueOut, u8 fallbackTargetTileX, u8 fallbackTargetTileY, s32 footprintModeActive, void *effectResultBuffer, s32 effectResultClearCount);
extern void UiWindow_SetPercentAndValue(u8 percentInput, s16 valueInput);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern void Battle_UpdateAbilityTargetWindowAndCursor(u8 *battleContext, s32 actingUnit, s32 targetUnit, u16 abilityId, s32 optionalUnitWindowImagesEnabled, u8 sourceTileX, u8 sourceTileY, u8 fallbackTargetTileX, u8 fallbackTargetTileY, s32 skipReactionPreview, s32 fallbackReactionPreviewEnabled, s32 footprintModeActive, void *previewResults, s32 previewResultCount);
extern s32 UiWindow_GetSharedMessageWindowState(s32 windowId);
extern s32 HitRects_InitIndexedStorage(s32 n);
extern void HitRects_Add(s32 h, s32 *r, s32 n);
extern void HitRects_Register(s32 h);
extern s32 UiWindow_GetPercentValueBounds(s32 *boundsOut);
extern s32 UiWindow_GetTargetConfirmationHitRect(s32 *hitRect);

extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(s32 hitRects, u32 x, u32 y, s32 z);
extern void Sound_PlayMenuEffect(s32 effectId);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
extern void *UnitActorManager_FindActorCoveringTile(void *actorManager, u32 x, u32 y);
extern s32 UnitActor_GetUnit(void *actor);
extern s32 Battle_TestAbilityTargetArea(u8 *battleContext, s32 actingUnit, s32 weaponId, u16 abilityId, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, s32 tileListFlags, s32 j, s32 useAdjacentTargetCheck, s16 *targetTileHasNoActorOut);
extern void HitRects_Unregister(s32 h);
extern void UiWindow_HidePercentAndValue(void);
extern void Battle_EnableCursorHeightWindow(void);
#pragma opt_propagation off
#pragma opt_lifetimes off

s32 Battle_RunAbilityTargetConfirmation(u8 *targetSelectionOutput, BattleContext *battleContext, s32 actingUnit, UnitActorPositionPrefixView *actingActor, AbilityTargetSelectionView *abilitySelection, u8 targetTileX, u8 targetTileY, s32 selectCursorUnitOnCancel, s32 forceBasicDirectionSelection, u16 footprintTargetMode, s32 inputPolicyUnit)
{
    s16 targetTileHasNoActor;
    u32 (targetUnits)[18];
    UnitWindowSelectionDescriptor windowSelectionDescriptor;
    u8 (previewResultBuffer)[0xb0];
    s16 initialCursorTileX;
    void *cancelCursorActor;
    s32 footprintModeActive;
    s16 initialCursorTileHeight;
    s16 initialCursorTileY;
    s32 hitRectangle[4];
    s16 initialPreviewPercent;
    s16 initialPreviewValue;
    s16 previewPercent;
    s32 selectedTargetIndex;
    u8 firstTargetTileX;
    BattleContext *taskContextView;
    s16 previewValue;
    s16 cancelCursorTileX;
    s32 r10;
    u8 firstTargetTileY;
    s16 cancelCursorTileHeight;
    u8 touchX;
    s32 lastTargetIndex;
    u8 savedCursorMode;
    s32 targetCount;
    s32 savedUnitSelectionEnabled;
    s32 previewResultCount;
    u8 touchY;
    s32 confirmationHitStorage;
    s32 targetAreaRejected;
    s16 cancelCursorTileY;
    s32 optionalUnitWindowImagesEnabled;
    s32 targetAreaWeapon;
    s32 collectedTargetsAvailable;
    MI_CpuFill8(targetUnits, 0, 0x48);
    savedCursorMode = MapCursor_GetMode();
    if (battleContext->battleFlags & 1) {
        savedUnitSelectionEnabled = 1;
    } else {
        savedUnitSelectionEnabled = 0;
    }
    Battle_SetUnitSelectionEnabled(0);
    Battle_DisableCursorHeightWindow();
    if (footprintTargetMode == 0) {
        if (forceBasicDirectionSelection != 0) {
            targetAreaWeapon = 0;
        } else {
            targetAreaWeapon = Unit_GetNthWeapon(actingUnit, 0);
        }
        if (Battle_RefreshAbilityTargetHighlights((u8 *)battleContext, actingUnit, targetAreaWeapon, abilitySelection->abilityId, (u8)(actingActor->worldX / 32), (u8)(actingActor->worldZ / 32), (s8)targetTileX, (s8)targetTileY, 1) == 0) return 0;
    }
    if (abilitySelection->targetSelectionMode == 1 && abilitySelection->explicitTargetUnit != 0) {
        targetUnits[0] = abilitySelection->explicitTargetUnit;
        targetCount = 1;
        collectedTargetsAvailable = 0;
    } else {
        targetCount = Battle_CollectAbilityTargetUnits(targetUnits, (u8 *)battleContext, actingUnit, actingActor, abilitySelection, targetTileX, targetTileY, footprintTargetMode);
        UnitActor_SetPalettePulseEnabledForUnitArray(targetUnits, targetCount, 1);
        if (targetCount != 0) {
            collectedTargetsAvailable = 1;
        } else {
            collectedTargetsAvailable = 0;
        }
    }
    selectedTargetIndex = 0;
    MI_CpuFill8(&windowSelectionDescriptor, 0, 8);
    if (forceBasicDirectionSelection != 0) {
        windowSelectionDescriptor.messageId = 0x235b;
    } else if (footprintTargetMode != 0) {
        windowSelectionDescriptor.messageId = (u32)footprintTargetMode + 0x234d;
    } else {
        windowSelectionDescriptor.messageId = abilitySelection->abilityId + 0xbb8;
    }
    windowSelectionDescriptor.b2 = 2;
    Battle_SetUnitWindowSelection(actingUnit, 0, 0, &windowSelectionDescriptor);
    AbilityData_GetRecord(abilitySelection->abilityId);
    if (collectedTargetsAvailable == 0 || Ability_HasBeyondUnitRelocationOperation(abilitySelection->abilityId) != 0) {
        MapCursor_SetModeForAbility(inputPolicyUnit, abilitySelection->abilityId, 0);
    } else {
        MapCursor_GetTilePosition(&initialCursorTileX, &initialCursorTileHeight, &initialCursorTileY);
        selectedTargetIndex = UnitList_FindIndexAtTile(targetUnits, targetCount, (u8)initialCursorTileX, (u8)initialCursorTileY);
        if (savedCursorMode == 0 || selectedTargetIndex < 0) {
            selectedTargetIndex = 0;
            Unit_GetTilePosition(targetUnits[0], &firstTargetTileX, &firstTargetTileY);
            MapCursor_SetTilePosition(firstTargetTileX, firstTargetTileY);
        }
        MapCursor_SetModeForAbility(inputPolicyUnit, abilitySelection->abilityId, 4);
    }
    if (forceBasicDirectionSelection == 0 && targetCount > 0) {
        previewResultCount = Battle_CalculateAbilityTargetPreview((u8 *)battleContext, abilitySelection->abilityId, actingUnit, targetUnits[selectedTargetIndex], &initialPreviewPercent, &initialPreviewValue, targetTileX, targetTileY, footprintTargetMode != 0, previewResultBuffer, 4);
        if (Ability_HasBeyondUnitRelocationOperation(abilitySelection->abilityId) == 0) {
            UiWindow_SetPercentAndValue(initialPreviewPercent, initialPreviewValue);
        }
    }
    optionalUnitWindowImagesEnabled = 0;
    if (targetCount > 1 && Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) {
        optionalUnitWindowImagesEnabled = 1;
    }
    footprintModeActive = (footprintTargetMode != 0);
    r10 = (abilitySelection->targetSelectionMode == 2);
    Battle_UpdateAbilityTargetWindowAndCursor((u8 *)battleContext, actingUnit, targetUnits[selectedTargetIndex], abilitySelection->abilityId, optionalUnitWindowImagesEnabled, (u8)(actingActor->worldX / 32), (u8)(actingActor->worldZ / 32), targetTileX, targetTileY, forceBasicDirectionSelection, r10, footprintModeActive, previewResultBuffer, previewResultCount);
    do {
        battleContext->task->yield(1);
    } while (UiWindow_GetSharedMessageWindowState(0) != 4);
    confirmationHitStorage = HitRects_InitIndexedStorage(0);
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        hitRectangle[0] = 0;
        hitRectangle[1] = 0;
        hitRectangle[2] = 0x100;
        hitRectangle[3] = 0xc0;
        HitRects_Add(confirmationHitStorage, hitRectangle, 0x10);
        HitRects_Register(confirmationHitStorage);
    } else if (targetCount > 0) {
        if (forceBasicDirectionSelection == 0) {
            if (UiWindow_GetPercentValueBounds(hitRectangle) != 0) HitRects_Add(confirmationHitStorage, hitRectangle, 0x10);
        }
        if (UiWindow_GetTargetConfirmationHitRect(hitRectangle) != 0) HitRects_Add(confirmationHitStorage, hitRectangle, 0x10);
        HitRects_Register(confirmationHitStorage);
    } else {
        switch ((s32)abilitySelection->abilityId) {
        case 0x198: case 0x199: case 0x19a: case 0x19b: case 0x1c5:
            if (UiWindow_GetTargetConfirmationHitRect(hitRectangle) != 0) {
                hitRectangle[2] >>= 1;
                HitRects_Add(confirmationHitStorage, hitRectangle, 0x10);
                HitRects_Register(confirmationHitStorage);
            }
            break;
        default:
            break;
        }
    }
    lastTargetIndex = (s32)((u32)targetCount - 1);
    taskContextView = battleContext;
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
            r10 = 1;
            Task_WaitForInputOrTimeout((TaskRecord *)taskContextView->task, 0x78, r10, 0xa9, (void *)confirmationHitStorage);
            goto L3c50;
        }
        r10 = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_FindAt(confirmationHitStorage, touchX, touchY, 0x10) >= 0) {
                    r10 = 1;
                } else {
                    r10 = 2;
                }
            }
        }
        if (targetCount > 1 && Ability_HasBeyondUnitRelocationOperation(abilitySelection->abilityId) == 0) {
            if (r10 & 0x110) {
                selectedTargetIndex = (s32)((u32)selectedTargetIndex + 1);
                if (selectedTargetIndex >= targetCount) selectedTargetIndex = 0;
                previewResultCount = Battle_CalculateAbilityTargetPreview((u8 *)battleContext, abilitySelection->abilityId, actingUnit, targetUnits[selectedTargetIndex], &previewPercent, &previewValue, targetTileX, targetTileY, footprintTargetMode != 0, previewResultBuffer, 4);
                {
                    s32 hasFootprintTargetMode = (footprintTargetMode != 0);
                    s32 useFallbackReactionPreview = (abilitySelection->targetSelectionMode == 2);
                Battle_UpdateAbilityTargetWindowAndCursor((u8 *)battleContext, actingUnit, targetUnits[selectedTargetIndex], abilitySelection->abilityId, optionalUnitWindowImagesEnabled, (u8)(actingActor->worldX / 32), (u8)(actingActor->worldZ / 32), targetTileX, targetTileY, forceBasicDirectionSelection, useFallbackReactionPreview, hasFootprintTargetMode, previewResultBuffer, previewResultCount);
                }
                Sound_PlayMenuEffect(6);
                if (Ability_HasBeyondUnitRelocationOperation(abilitySelection->abilityId) == 0) {
                    UiWindow_SetPercentAndValue(previewPercent, previewValue);
                }
            } else if (r10 & 0x220) {
                selectedTargetIndex = (s32)((u32)selectedTargetIndex - 1);
                if (selectedTargetIndex < 0) selectedTargetIndex = lastTargetIndex;
                previewResultCount = Battle_CalculateAbilityTargetPreview((u8 *)battleContext, abilitySelection->abilityId, actingUnit, targetUnits[selectedTargetIndex], &previewPercent, &previewValue, targetTileX, targetTileY, footprintTargetMode != 0, previewResultBuffer, 4);
                {
                    s32 hasFootprintTargetMode = (footprintTargetMode != 0);
                    s32 useFallbackReactionPreview = (abilitySelection->targetSelectionMode == 2);
                Battle_UpdateAbilityTargetWindowAndCursor((u8 *)battleContext, actingUnit, targetUnits[selectedTargetIndex], abilitySelection->abilityId, optionalUnitWindowImagesEnabled, (u8)(actingActor->worldX / 32), (u8)(actingActor->worldZ / 32), targetTileX, targetTileY, forceBasicDirectionSelection, useFallbackReactionPreview, hasFootprintTargetMode, previewResultBuffer, previewResultCount);
                }
                Sound_PlayMenuEffect(6);
                if (Ability_HasBeyondUnitRelocationOperation(abilitySelection->abilityId) == 0) {
                    UiWindow_SetPercentAndValue(previewPercent, previewValue);
                }
            }
        }
L3c50:
        if (r10 & 2) {
            if (abilitySelection->targetSelectionMode == 4) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(4);
                UnitActor_SetPalettePulseEnabledForUnitArray(targetUnits, targetCount, 0);
                battleContext->task->yield(1);
                MapCursor_SetModeForAbility(inputPolicyUnit, abilitySelection->abilityId, savedCursorMode);
                if (savedCursorMode == 0 || selectCursorUnitOnCancel == 0) {
                    Battle_SetUnitWindowSelectionFromUnit(0, 0);
                } else {
                    MapCursor_GetTilePosition(&cancelCursorTileX, &cancelCursorTileHeight, &cancelCursorTileY);
                    cancelCursorActor = UnitActorManager_FindActorCoveringTile((u8 *)&battleContext->actorManager, (u8)cancelCursorTileX, (u8)cancelCursorTileY);
                    if (cancelCursorActor == 0) {
                        Battle_SetUnitWindowSelectionFromUnit(0, 0);
                        Battle_SetUnitSelectionEnabled(savedUnitSelectionEnabled);
                    } else {
                        MI_CpuFill8(&windowSelectionDescriptor, 0, 8);
                        windowSelectionDescriptor.b2 = 2;
                        Battle_SetUnitWindowSelection(UnitActor_GetUnit(cancelCursorActor), 1, 0, &windowSelectionDescriptor);
                        Battle_SetUnitSelectionEnabled(savedUnitSelectionEnabled);
                    }
                }
                r10 = 0;
                break;
            }
        }
        if (r10 & 1) {
            targetAreaRejected = 0;
            if (footprintTargetMode == 0 && abilitySelection->targetSelectionMode != 4) {
                if (forceBasicDirectionSelection != 0) {
                    targetAreaWeapon = 0;
                } else {
                    targetAreaWeapon = Unit_GetNthWeapon(actingUnit, 0);
                }
                if (Battle_TestAbilityTargetArea((u8 *)battleContext, actingUnit, targetAreaWeapon, abilitySelection->abilityId, (u8)(actingActor->worldX / 32), (u8)(actingActor->worldZ / 32), targetTileX, targetTileY, 1, 1, forceBasicDirectionSelection, &targetTileHasNoActor) == 0) {
                    targetAreaRejected = 1;
                }
            }
            if (targetAreaRejected == 0) {
                r10 = 1;
            } else {
                r10 = 0;
            }
            if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) r10 = 1;
            if (r10 == 0) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(1);
                Battle_SetUnitWindowSelectionFromUnit(0, 0);
                UnitActor_SetPalettePulseEnabledForUnitArray(targetUnits, targetCount, 0);
                *(volatile u8 *)targetSelectionOutput = targetTileX;
                targetSelectionOutput[1] = targetTileY;
                ((FootprintTargetModeBitsView *)(targetSelectionOutput + 2))->footprintTargetMode = (u8)footprintTargetMode;
                r10 = 1;
                break;
            }
        }
        taskContextView->task->yield(1);
    }
    HitRects_Unregister(confirmationHitStorage);
    Battle_UpdateAbilityTargetWindowAndCursor((u8 *)battleContext, 0, 0, abilitySelection->abilityId, 0, 0, 0, 0, 0, forceBasicDirectionSelection, 0, footprintTargetMode != 0, 0, 0);
    UiWindow_HidePercentAndValue();
    if (r10 == 0) Battle_EnableCursorHeightWindow();
    return r10;
}
