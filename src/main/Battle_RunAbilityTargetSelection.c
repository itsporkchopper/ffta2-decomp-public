#include "task.h"
#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"

extern void Map_SetTileHighlightDrawingEnabled(u32 enabled);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Battle_RunAbilityDirectionSelection(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, void *abilitySelection, u32 choiceConfiguration, u32 forceBasicDirectionSelection, u32 inputPolicyUnit);
extern u32 Ability_PrefersDirectionTargetSelection(u32 abilityId);
extern u32 Ability_PrefersActorCenteredTargetSelection(u32 abilityId);
extern u32 Ability_HasOperation0FWithTargetModeNineteen(u32 abilityId);
extern u32 Ability_UsesTargetModeEighteen(u32 abilityId);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 unit);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 targetSelectionOut, BattleContext *battleContext, u32 actingUnit, void *unitActor, u32 *abilitySelection, u32 choiceConfiguration, u32 targetTileX, u32 targetTileY, u32 restoreHoveredUnitWindowGate, u32 forceBasicDirectionSelection, u32 targetTileHasNoActor, u32 footprintTargetMode, u32 inputPolicyUnit);
extern void MapCursor_SetModeForAbility(u32 inputPolicyUnit, u32 abilityId, u32 requestedMode);
extern void Battle_SetUnitSelectionEnabled(u32 enabled);
extern u32 Battle_RunAbilityTargetTileSelection(u32 actionCommand, BattleContext *battleContext, u32 actingUnit, void *unitActor, u32 *commandSelection, u32 choiceConfiguration, u32 inputPolicyUnit);
extern void UnitActor_ResetLinkedListColors(u8 *actorManager);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 unit, u32 requestUnitSelection);
extern void Battle_RemoveFirstActionCommand(BattleContext *self);
extern void MapCursor_SetMode(u32 mode);
extern const char gBattleAbilityTargetSelectionCompletionArgumentFormat[];

typedef struct { u32 selectionWords[4]; } BattleCommandSelectionWordsView;
typedef struct { u8 pad[0xc]; BattleCommandSelectionWordsView selection; } BattleTargetActionCommandView;
typedef struct { u32 abilityId; u32 abilityEntryIndex; u32 c; u32 d; } BattleDirectionAbilitySelectionView;

u32 Battle_RunAbilityTargetSelection(BattleTargetActionCommandView *actionCommand, BattleContext *battleContext, u32 actingUnit, u32 footprintTargetMode, BattleCommandSelectionWordsView *commandSelection, u32 choiceConfiguration, u32 forceBasicDirectionSelection, u32 inputPolicyUnit)
{
    u32 targetSelectionResult;
    s8 targetTileX;
    s32 targetTileY;
    UnitActor *unitActor;
    BattleDirectionAbilitySelectionView directionSelection;

    actionCommand->selection = *commandSelection;
    Map_SetTileHighlightDrawingEnabled(0);
    if (forceBasicDirectionSelection != 0) {
        MI_CpuFill8(&directionSelection, 0, 0x10);
        directionSelection.abilityId = 0x31f;
        directionSelection.abilityEntryIndex = 0;
        targetSelectionResult = Battle_RunAbilityDirectionSelection((u32)actionCommand, battleContext, actingUnit, &directionSelection, choiceConfiguration, 1, inputPolicyUnit);
    } else if (footprintTargetMode == 0 && Ability_PrefersDirectionTargetSelection((u16)commandSelection->selectionWords[0]) != 0) {
        targetSelectionResult = Battle_RunAbilityDirectionSelection((u32)actionCommand, battleContext, actingUnit, commandSelection, choiceConfiguration, 0, inputPolicyUnit);
    } else if (footprintTargetMode != 0 || Ability_PrefersActorCenteredTargetSelection((u16)commandSelection->selectionWords[0]) != 0 || (Ability_HasOperation0FWithTargetModeNineteen((u16)commandSelection->selectionWords[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(actingUnit) != 0) || Ability_UsesTargetModeEighteen((u16)commandSelection->selectionWords[0]) != 0) {
        s16 actorWorldX;
        s16 actorWorldZ;
        unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actingUnit);
        actorWorldX = unitActor->worldX;
        actorWorldZ = unitActor->worldZ;
        targetTileX = (s8)(actorWorldX / 32);
        targetTileY = (s8)(actorWorldZ / 32);
        if (Ability_HasOperation0FWithTargetModeNineteen((u16)commandSelection->selectionWords[0]) != 0 && Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
            u8 *queuedAction = (u8 *)battleContext->actionCommandQueue;
            targetTileX = (s8)queuedAction[0x18];
            targetTileY = (s8)queuedAction[0x19];
        }
        targetSelectionResult = Battle_RunAbilityTargetSelectionByType((u32)actionCommand, battleContext, actingUnit, unitActor, (u32 *)commandSelection, choiceConfiguration, (u8)targetTileX, (u8)targetTileY, 0, 0, 0, footprintTargetMode, inputPolicyUnit);
    } else {
        unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actingUnit);
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) {
            MapCursor_SetModeForAbility(inputPolicyUnit, (u16)commandSelection->selectionWords[0], 1);
            Battle_SetUnitSelectionEnabled(1);
            battleContext->task->yield(1);
        } else {
            MapCursor_SetModeForAbility(inputPolicyUnit, (u16)commandSelection->selectionWords[0], 4);
            Battle_SetUnitSelectionEnabled(0);
            Task_WaitForInputOrTimeout((TaskRecord *)battleContext->task, 8, 1, 0xa9, 0);
        }
        targetSelectionResult = Battle_RunAbilityTargetTileSelection((u32)actionCommand, battleContext, actingUnit, unitActor, (u32 *)commandSelection, choiceConfiguration, inputPolicyUnit);
    }
    UnitActor_ResetLinkedListColors((u8 *)&battleContext->actorManager);
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    Battle_SetUnitWindowSelectionFromUnit(0, 1);
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        Battle_RemoveFirstActionCommand(battleContext);
        Task_WaitForInputOrTimeout((TaskRecord *)battleContext->task, 8, 1, 0xa9, 0);
    } else {
        battleContext->task->yield(1);
    }
    MapCursor_SetMode(0);
    Battle_SetUnitSelectionEnabled(0);
    ScriptVm_PushArguments(battleContext->battleScriptVm, gBattleAbilityTargetSelectionCompletionArgumentFormat, actingUnit);
    ScriptVm_CallFunction(battleContext->battleScriptVm, 5, 1);
    return targetSelectionResult;
}
