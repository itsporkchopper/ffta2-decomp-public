#include "types.h"

extern void Map_SetTileHighlightDrawingEnabled(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Battle_RunAbilityDirectionSelection(u32 a, u8 *b, u32 c, void *d, u32 f, u32 g, u32 h);
extern u32 Ability_PrefersDirectionTargetSelection(u32 a);
extern u32 Ability_PrefersActorCenteredTargetSelection(u32 a);
extern u32 Ability_HasOperation0FWithTargetModeNineteen(u32 a);
extern u32 Ability_UsesTargetModeEighteen(u32 a);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern u8 *UnitActor_FindByUnit(u8 *a, u32 b);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 a, u8 *b, u32 c, void *d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern void Battle_SetUnitSelectionEnabled(u32 a);
extern void Task_WaitForInputOrTimeout(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 Battle_RunAbilityTargetTileSelection(u32 a, u8 *b, u32 c, void *d, u32 *e, u32 s, u32 t);
extern void UnitActor_ResetLinkedListColors(u8 *a);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, u32 b);
extern void Battle_RemoveFirstActionCommand(u8 *a);
extern void MapCursor_SetMode(u32 a);
extern void ScriptVm_PushArguments(u32 a, const char *b, u32 c);
extern void ScriptVm_CallFunction(u32 a, u32 b, u32 c);
extern const char gBattleAbilityTargetSelectionCompletionArgumentFormat[];

typedef struct { u32 selectionWords[4]; } BattleCommandSelectionWordsView;
typedef struct { u8 pad[0xc]; BattleCommandSelectionWordsView selection; } BattleTargetActionCommandView;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*waitCallback)(u32); } *taskContext; u32 battleScriptVm; u8 pad2[0x18]; u32 queuedCommandHead; } BattleTargetSelectionContextView;
typedef struct { u32 abilityId; u32 abilityEntryIndex; u32 c; u32 d; } BattleDirectionAbilitySelectionView;

u32 Battle_RunAbilityTargetSelection(BattleTargetActionCommandView *actionCommand, u8 *battleContext, u32 actingUnit, u32 d, BattleCommandSelectionWordsView *commandSelection, u32 choiceConfiguration, u32 g, u32 inputPolicyUnit)
{
    u32 targetSelectionResult;
    s8 targetTileX;
    s32 targetTileY;
    u8 *unitActor;
    BattleDirectionAbilitySelectionView directionSelection;

    actionCommand->selection = *commandSelection;
    Map_SetTileHighlightDrawingEnabled(0);
    if (g != 0) {
        MI_CpuFill8(&directionSelection, 0, 0x10);
        directionSelection.abilityId = 0x31f;
        directionSelection.abilityEntryIndex = 0;
        targetSelectionResult = Battle_RunAbilityDirectionSelection((u32)actionCommand, battleContext, actingUnit, &directionSelection, choiceConfiguration, 1, inputPolicyUnit);
    } else if (d == 0 && Ability_PrefersDirectionTargetSelection((u16)commandSelection->selectionWords[0]) != 0) {
        targetSelectionResult = Battle_RunAbilityDirectionSelection((u32)actionCommand, battleContext, actingUnit, commandSelection, choiceConfiguration, 0, inputPolicyUnit);
    } else if (d != 0 || Ability_PrefersActorCenteredTargetSelection((u16)commandSelection->selectionWords[0]) != 0 || (Ability_HasOperation0FWithTargetModeNineteen((u16)commandSelection->selectionWords[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(actingUnit) != 0) || Ability_UsesTargetModeEighteen((u16)commandSelection->selectionWords[0]) != 0) {
        s16 actorWorldX;
        s16 actorWorldZ;
        unitActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, actingUnit);
        actorWorldX = *(s16 *)(unitActor + 0x30);
        actorWorldZ = *(s16 *)(unitActor + 0x34);
        targetTileX = (s8)(actorWorldX / 32);
        targetTileY = (s8)(actorWorldZ / 32);
        if (Ability_HasOperation0FWithTargetModeNineteen((u16)commandSelection->selectionWords[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
            u8 *queuedAction = (u8 *)((BattleTargetSelectionContextView *)(battleContext + 0xc000))->queuedCommandHead;
            targetTileX = (s8)queuedAction[0x18];
            targetTileY = (s8)queuedAction[0x19];
        }
        targetSelectionResult = Battle_RunAbilityTargetSelectionByType((u32)actionCommand, battleContext, actingUnit, unitActor, (u32 *)commandSelection, choiceConfiguration, (u8)targetTileX, (u8)targetTileY, 0, 0, 0, d, inputPolicyUnit);
    } else {
        unitActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, actingUnit);
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) {
            MapCursor_SetModeForAbility(inputPolicyUnit, (u16)commandSelection->selectionWords[0], 1);
            Battle_SetUnitSelectionEnabled(1);
            ((BattleTargetSelectionContextView *)(battleContext + 0xc000))->taskContext->waitCallback(1);
        } else {
            MapCursor_SetModeForAbility(inputPolicyUnit, (u16)commandSelection->selectionWords[0], 4);
            Battle_SetUnitSelectionEnabled(0);
            Task_WaitForInputOrTimeout(*(u32 *)(battleContext + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
        }
        targetSelectionResult = Battle_RunAbilityTargetTileSelection((u32)actionCommand, battleContext, actingUnit, unitActor, (u32 *)commandSelection, choiceConfiguration, inputPolicyUnit);
    }
    UnitActor_ResetLinkedListColors(battleContext + 0x1b8 + 0x9c00);
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    Battle_SetUnitWindowSelectionFromUnit(0, 1);
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        Battle_RemoveFirstActionCommand(battleContext);
        Task_WaitForInputOrTimeout(*(u32 *)(battleContext + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        ((BattleTargetSelectionContextView *)(battleContext + 0xc000))->taskContext->waitCallback(1);
    }
    MapCursor_SetMode(0);
    Battle_SetUnitSelectionEnabled(0);
    ScriptVm_PushArguments(((BattleTargetSelectionContextView *)(battleContext + 0xc000))->battleScriptVm, gBattleAbilityTargetSelectionCompletionArgumentFormat, actingUnit);
    ScriptVm_CallFunction(((BattleTargetSelectionContextView *)(battleContext + 0xc000))->battleScriptVm, 5, 1);
    return targetSelectionResult;
}
