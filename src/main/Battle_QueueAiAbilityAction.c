#include "ability_data.h"
#include "battle_slot.h"
#include "battle_context.h"
#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
extern s32 Battle_GetListedAiAbilityValue(UnitAiRuntime *aiContext, u32 abilityId);
extern s32 Unit_CalculateAbilityCost(u32 unit, u32 abilityId);
extern BattleContext *Battle_GetContext(void);
extern BattleActionCommand *Battle_FindFreeActionCommand(u8 *battleContext);
extern void Battle_AppendActionCommand(u8 *battleContext, BattleActionCommand *actionCommand);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(u32 abilityId);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, s32 weaponId, u32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern void Dir_ShufflePositions(u8 *tilePairs, s32 tileCount);
extern u32 Unit_GetRandomStockItem(u32 unit);
extern u32 Battle_GetAiAbilityEvaluationFlags(UnitAiRuntime *aiContext);
extern s32 Ability_AllowsAiReferenceAbilityComparison(u32 abilityId);
extern s32 Unit_GetNthWeapon(u32 unit, s32 weaponIndex);
extern u8 *Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern s32 Battle_FindAiActionCandidateIndexByKey(UnitAiRuntime *aiContext, s32 targetUnit);
extern AiActionCandidate *Battle_GetAiActionCandidateByIndex(UnitAiRuntime *aiContext, s32 candidateIndex);
extern s32 Battle_FindNextAiActionCandidateForUnit(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit);
s32 Battle_QueueAiAbilityAction(UnitAiRuntime *aiContext, u32 abilityId, u32 targetTileX, u32 targetTileY)
{
    s32 listedAbilityValue, abilityCost;
    BattleActionCommand *queuedCommand;
    u8 *targetTileCandidates;
    listedAbilityValue = Battle_GetListedAiAbilityValue(aiContext, abilityId);
    abilityCost = Unit_CalculateAbilityCost(aiContext->actingUnit, abilityId);
    if (abilityCost != 0) {
        s32 remainingBudgetAfterCost = aiContext->abilityCostBudget - abilityCost;
        if (remainingBudgetAfterCost < 0) remainingBudgetAfterCost = 0;
        aiContext->abilityCostBudget = remainingBudgetAfterCost;
    }
    queuedCommand = Battle_FindFreeActionCommand((u8 *)Battle_GetContext());
    queuedCommand->flags |= 1;
    Battle_AppendActionCommand((u8 *)Battle_GetContext(), queuedCommand);
    queuedCommand->selectionResult = 0x80000000;
    queuedCommand->abilityId = abilityId;
    queuedCommand->listedAbilityValue = listedAbilityValue;
    queuedCommand->targetTileX = targetTileX;
    queuedCommand->targetTileY = targetTileY;
    queuedCommand->selectionArgument = 0;
    queuedCommand->selectionKind = 0;
    if (Ability_HasOperation0FWithTargetModeNineteen(abilityId) != 0) {
        u32 sourceTileY = aiContext->sourceTileY;
        u32 sourceTileX = aiContext->sourceTileX;
        s32 targetTileCount;
        targetTileCandidates = aiContext->tileWorkspace;
        targetTileCount = Battle_BuildAbilityTileList(targetTileCandidates, aiContext->actingUnit, 0, abilityId, 0, sourceTileX, sourceTileY, (s8)sourceTileX, (s8)sourceTileY);
        if (targetTileCount != 0) {
            Dir_ShufflePositions(targetTileCandidates, targetTileCount);
            queuedCommand->targetTileX = targetTileCandidates[0];
            queuedCommand->targetTileY = targetTileCandidates[1];
        }
    }
    queuedCommand->selectionKind = AbilityData_GetRecord(queuedCommand->abilityId)->unk_0f;
    if (queuedCommand->selectionKind == 6) *(u16 *)&queuedCommand->selectionArgument = Unit_GetRandomStockItem(aiContext->actingUnit);
    if (aiContext->scriptFlags & 4) {
        queuedCommand->selectionKind = 9;
        goto end;
    }
    if ((Battle_GetAiAbilityEvaluationFlags(aiContext) & 0x40) == 0) goto end;
    if ((aiContext->scriptFlags & 8) == 0) goto end;
    if (Ability_AllowsAiReferenceAbilityComparison(abilityId) == 0) goto end;
    {
        s32 affectedTileCount;
        u32 savedTileX;
        u32 savedTileY;
        u8 *affectedTiles;
        s32 affectedTileIndex;
        s32 candidateFlagCheckPassed;
        s32 candidateIndex;
        BattleSlot *battleSlot;
        s32 targetUnit;
        s32 weaponId;
        BattleActionCommand *queuedCommandCursor;
        AiActionCandidate *actionCandidate;
        affectedTiles = aiContext->tileWorkspace;
        weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
        affectedTileCount = Battle_BuildAbilityTileList(affectedTiles, aiContext->actingUnit, weaponId, abilityId, 1, targetTileX, targetTileY, (s8)targetTileX, (s8)targetTileY);
        candidateFlagCheckPassed = 1;
        battleSlot = (BattleSlot *)Unit_GetProperty(aiContext->actingUnit, 1);
        savedTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e) & 0xff;
        savedTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f) & 0xff;
        queuedCommandCursor = Battle_GetContext()->actionCommandQueue;
        goto c0;
    b0:
        if (queuedCommandCursor->selectionResult == 0x40000000) {
            battleSlot->tileX = queuedCommandCursor->targetTileX;
            battleSlot->tileY = queuedCommandCursor->targetTileY;
        }
        queuedCommandCursor = queuedCommandCursor->next;
    c0:
        if (queuedCommandCursor != 0) goto b0;
        affectedTileIndex = 0;
        goto c1;
    b1:
        targetUnit = Unit_FindAtTile(affectedTiles[affectedTileIndex * 2], affectedTiles[affectedTileIndex * 2 + 1]);
        if (targetUnit == 0) goto n1;
        candidateIndex = Battle_FindAiActionCandidateIndexByKey(aiContext, targetUnit);
        goto c2;
    b2:
        actionCandidate = Battle_GetAiActionCandidateByIndex(aiContext, candidateIndex);
        if (actionCandidate->abilityId == abilityId) {
            if ((actionCandidate->candidateFlags & 4) == 0) { candidateFlagCheckPassed = 0; goto n1; }
        }
        candidateIndex = Battle_FindNextAiActionCandidateForUnit(aiContext, candidateIndex, targetUnit);
    c2:
        if (candidateIndex >= 0) goto b2;
    n1:
        affectedTileIndex++;
    c1:
        if (affectedTileIndex < affectedTileCount && candidateFlagCheckPassed != 0) goto b1;
        battleSlot->tileX = savedTileX;
        battleSlot->tileY = savedTileY;
        if (candidateFlagCheckPassed != 0) queuedCommand->selectionKind = 2;
    }
    end:
    return 1;
}
