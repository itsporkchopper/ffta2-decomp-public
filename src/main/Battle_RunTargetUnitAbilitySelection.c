#include "types.h"

extern u32 MapCursor_GetMode(void);
extern void UnitActor_ResetLinkedListColors(u8 *a);
extern u32 UnitActor_FindUnitAtTile(u8 *a, u8 b, u8 c);
extern void Map_ClearAllTileHighlightCodes(void);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern void MapCursor_SetTilePosition(u8 a, u8 b);
extern void Battle_SetUnitSelectionEnabled(u32 a);
extern void UnitActor_GetRenderPositionByUnit(u32 a, s16 *b);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern s32 Battle_GetCameraMoveState(void);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, u32 b);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void BattleMenu_CreateChoiceHost(void *a);
extern void Battle_RunUnitCommandSelection(void *a, void *b, u32 c);
extern void Battle_RemoveFirstActionCommand(u8 *a);
extern void *Mem_AllocHeap5(u32 a);
extern s32 Unit_BuildUsableAbilityRows(u32 a, void *b, u32 c);
extern void Mem_Free(void *a);
extern u32 Battle_RunAbilityTargetSelection(u32 a, u8 *b, u32 c, u32 d, void *e, void *f, u32 g, u32 h);

#pragma opt_strength_reduction off

typedef struct { u32 w[4]; u32 choiceMode : 6; u32 mid : 26; } BattleTargetUnitChoiceConfigurationView;
typedef struct { u32 abilityIdOrStatus; u32 abilityEntryIndex; u8 selectionKind; u8 pad[3]; u32 selectionArgument; } BattleTargetUnitAbilityChoiceResult;
typedef struct { u16 abilityId; u16 abilityEntryIndex; u32 pad; } BattleUsableAbilityRowView;
typedef struct { u8 pad[0x14]; u16 abilityEntryIndex; u16 abilityId; u8 pad2[8]; u8 selectionKind; u8 pad3[3]; } BattleQueuedAbilityCommandView;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*stepCallback)(u32); } *taskContext; u8 pad2[0x1c]; BattleQueuedAbilityCommandView *queuedCommandHead; } BattleTargetUnitSelectionContextView;

static inline s32 nz(u32 v){ switch (v) { default: return 1; case 0x10000001: return 0; } }

u32 Battle_RunTargetUnitAbilitySelection(u32 *actionCommand, u8 *battleContext, u32 originalActingUnit, u32 z, u32 *originalCommandSelection, BattleTargetUnitChoiceConfigurationView *sourceChoiceConfiguration, u8 targetTileX, u8 targetTileY)
{
    u32 selectedAbilityId;
    u32 savedCursorMode;
    u32 targetUnit;
    BattleTargetUnitChoiceConfigurationView targetChoiceConfiguration;
    BattleTargetUnitAbilityChoiceResult abilityChoiceResult;
    s16 targetRenderPosition[3];
    BattleUsableAbilityRowView *usableAbilityRows;
    s32 abilityRowIndex;
    s32 usableAbilityCount;
    BattleQueuedAbilityCommandView *queuedAbilityCommand;

    savedCursorMode = MapCursor_GetMode();
    UnitActor_ResetLinkedListColors(battleContext + 0x1b8 + 0x9c00);
    targetUnit = UnitActor_FindUnitAtTile(battleContext + 0x1b8 + 0x9c00, targetTileX, targetTileY);
    if (targetUnit == 0) return 0;
    for (;;) {
        Map_ClearAllTileHighlightCodes();
        MapCursor_SetModeForAbility(originalActingUnit, (u16)*originalCommandSelection, 4);
        MapCursor_SetTilePosition(targetTileX, targetTileY);
        Battle_SetUnitSelectionEnabled(0);
        UnitActor_GetRenderPositionByUnit(targetUnit, targetRenderPosition);
        Battle_StartFourPointCameraMove(targetRenderPosition[0] - 0x80, targetRenderPosition[1] - 0x78, 0x10);
        goto cond;
body:
        ((BattleTargetUnitSelectionContextView *)(battleContext + 0xc000))->taskContext->stepCallback(1);
cond:
        if (Battle_GetCameraMoveState() != 0) goto body;
        targetChoiceConfiguration = *sourceChoiceConfiguration;
        targetChoiceConfiguration.w[2] = targetUnit;
        targetChoiceConfiguration.choiceMode = 0xc;
        Battle_SetUnitWindowSelectionFromUnit(targetUnit, 1);
        MI_CpuFill8(&abilityChoiceResult, 0, 0x10);
        if (Battle_UsesAutomaticUnitCommandInput(originalActingUnit) == 0) {
            BattleMenu_CreateChoiceHost(&targetChoiceConfiguration);
            Battle_RunUnitCommandSelection(&targetChoiceConfiguration, &abilityChoiceResult, *(u32 *)(battleContext + 0xc000 + 0x90c));
            if (!nz(abilityChoiceResult.abilityIdOrStatus)) {
                MapCursor_SetModeForAbility(originalActingUnit, (u16)*originalCommandSelection, savedCursorMode);
                Battle_SetUnitSelectionEnabled(1);
                return 0;
            }
        } else {
            Battle_RemoveFirstActionCommand(battleContext);
            queuedAbilityCommand = ((BattleTargetUnitSelectionContextView *)(battleContext + 0xc000))->queuedCommandHead;
            abilityChoiceResult.abilityIdOrStatus = queuedAbilityCommand->abilityId;
            abilityChoiceResult.abilityEntryIndex = queuedAbilityCommand->abilityEntryIndex;
            abilityChoiceResult.selectionKind = queuedAbilityCommand->selectionKind;
            abilityChoiceResult.selectionArgument = *(u32 *)((u8 *)queuedAbilityCommand + 0x1c);
            usableAbilityRows = Mem_AllocHeap5(0x400);
            usableAbilityCount = Unit_BuildUsableAbilityRows(0x20, usableAbilityRows, targetUnit);
            abilityRowIndex = 0;
            selectedAbilityId = abilityChoiceResult.abilityIdOrStatus;
            goto lc;
lb:
            if (selectedAbilityId == usableAbilityRows[abilityRowIndex].abilityId) {
                abilityChoiceResult.abilityEntryIndex = usableAbilityRows[abilityRowIndex].abilityEntryIndex;
                goto ld;
            }
            abilityRowIndex++;
lc:
            if (abilityRowIndex < usableAbilityCount) goto lb;
ld:
            Mem_Free(usableAbilityRows);
        }
        if (Battle_RunAbilityTargetSelection((u32)actionCommand, battleContext, targetUnit, 0, &abilityChoiceResult, &targetChoiceConfiguration, 0, originalActingUnit) != 0) {
            actionCommand[2] = targetUnit;
            return 1;
        }
    }
}
