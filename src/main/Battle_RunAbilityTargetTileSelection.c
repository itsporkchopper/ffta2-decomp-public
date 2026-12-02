#include "task.h"
#include "pad.h"
#pragma opt_common_subs off

extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern u32 Battle_RefreshAbilityTargetHighlights(u32 battleContext, u32 actingUnit, u32 weaponId, u32 abilityId, u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 i);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 unit);
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
extern void MapCursor_SetTilePosition(u32 tileX, u32 tileY);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);

extern u32 Battle_ApplyTouchConfirmCancel(u32);
extern void UiTextPanel_HideGroup(u32 groupSelector);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(u32 enabled);
extern u32 Battle_TestAbilityTargetArea(u32 battleContext, u32 actingUnit, u32 weaponId, u32 abilityId, u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 tileListFlags, u32 j, u32 useAdjacentTargetCheck, u32 *targetTileHasNoActorOut);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 targetSelectionOut, u32 battleContext, u32 actingUnit, u32 unitActor, u32 *abilitySelection, u32 choiceConfiguration, u32 targetTileX, u32 targetTileY, u32 restoreHoveredUnitWindowGate, u32 i, u32 targetTileHasNoActor, u32 footprintTargetMode, u32 inputPolicyUnit);


typedef struct { u8 pad[0x30]; s16 worldX; s16 pad2; s16 worldZ; } AbilityTargetActorPositionView;
typedef struct { u8 pad[0x18]; u8 targetTileX; u8 targetTileY; } QueuedAbilityTargetTileView;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*waitCallback)(u32); } *taskContext; u8 pad2[0x1c]; QueuedAbilityTargetTileView *queuedCommandHead; } BattleSelectionContextView;

u32 Battle_RunAbilityTargetTileSelection(u32 actionCommand, u8 *battleContext, u32 actingUnit, AbilityTargetActorPositionView *unitActor, u32 *commandSelection, u32 choiceConfiguration, u32 inputPolicyUnit)
{
    u8 targetTileX;
    u8 targetTileY;
    u32 effectiveButtons;
    u32 targetAreaAllowed;
    QueuedAbilityTargetTileView *queuedCommand;
    u8 *battleSelectionContext;
    s16 previousCursorTileX;
    s16 previousCursorTileHeight;
    s16 previousCursorTileY;
    s16 cursorTileX;
    s16 cursorTileHeight;
    s16 cursorTileY;
    u32 targetTileHasNoActor;

top:
    if (Battle_RefreshAbilityTargetHighlights((u32)battleContext, actingUnit, Unit_GetNthWeapon(actingUnit, 0), (u16)*commandSelection, (u8)(unitActor->worldX / 32), (u8)(unitActor->worldZ / 32), 0, 0, 0) == 0) return 0;
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        queuedCommand = ((BattleSelectionContextView *)(battleContext + 0xc000))->queuedCommandHead;
        MapCursor_GetTilePosition(&previousCursorTileX, &previousCursorTileHeight, &previousCursorTileY);
        { u32 queuedTargetTileX = queuedCommand->targetTileX;
        if (!(queuedTargetTileX == previousCursorTileX && queuedCommand->targetTileY == previousCursorTileY)) {
            MapCursor_SetTilePosition(queuedTargetTileX, queuedCommand->targetTileY);
            Sound_PlayMenuEffect(6);
        }
        }
        targetTileX = queuedCommand->targetTileX;
        targetTileY = queuedCommand->targetTileY;
        Task_WaitForInputOrTimeout((TaskRecord *)*(u32 *)(battleContext + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
    }
    battleSelectionContext = battleContext + 0xc000;
mid:
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        effectiveButtons = 1;
    } else {
        effectiveButtons = Pad_GetPressed();
        effectiveButtons = Battle_ApplyTouchConfirmCancel(effectiveButtons);
    }
    if (effectiveButtons & 2) {
        Sound_PlayMenuEffect(4);
        UiTextPanel_HideGroup(0);
        Map_ClearAllTileHighlightCodes();
        Map_SetTileHighlightDrawingEnabled(0);
        return 0;
    }
    if (effectiveButtons & 1) {
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) {
            MapCursor_GetTilePosition(&cursorTileX, &cursorTileHeight, &cursorTileY);
            targetTileX = cursorTileX;
            targetTileY = cursorTileY;
        }
        targetAreaAllowed = Battle_TestAbilityTargetArea((u32)battleContext, actingUnit, Unit_GetNthWeapon(actingUnit, 0), (u16)*commandSelection, (u8)(unitActor->worldX / 32), (u8)(unitActor->worldZ / 32), targetTileX, targetTileY, 0, 0, 0, &targetTileHasNoActor);
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) targetAreaAllowed = 1;
        if (targetAreaAllowed == 0) {
            Sound_PlayMenuEffect(10);
            goto l10;
        }
        Sound_PlayMenuEffect(1);
        UiTextPanel_HideGroup(0);
        if (Battle_RunAbilityTargetSelectionByType(actionCommand, (u32)battleContext, actingUnit, (u32)unitActor, commandSelection, choiceConfiguration, targetTileX, targetTileY, 1, 0, targetTileHasNoActor, 0, inputPolicyUnit) != 0) return 1;
        ((BattleSelectionContextView *)(battleContext + 0xc000))->taskContext->waitCallback(1);
        goto top;
    }
l10:
    ((BattleSelectionContextView *)battleSelectionContext)->taskContext->waitCallback(1);
    goto mid;
}
