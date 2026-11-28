#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
typedef struct { u8 p[0x10]; u32 selectionResult; u16 listedAbilityValue; u16 abilityId; u8 targetTileX; u8 targetTileY; u8 b1a; u8 b1b; u32 selectionArgument; u8 selectionKind; } AiQueuedAbilityCommandView;
typedef struct { u8 p[0x20]; u32 candidateFlags; u16 abilityId; } AiQueuedAbilityCandidatePrefixView;
typedef struct { u8 p[0x20]; u32 bits; } AiQueuedAbilityRecordPrefixView;
typedef struct { u32 actingUnit; u8 sourceTileX; u8 sourceTileY; u8 b6[4]; u16 ha; u8 pc[0x70]; u16 remainingCostBudget; } AiQueuedAbilityStatePrefixView;
typedef struct { u32 next; u8 pad[0xc]; u32 selectionResult; u8 p14[4]; u8 targetTileX; u8 targetTileY; } AiQueuedCommandPositionPrefixView;
typedef struct { u32 pad : 12; u32 b12 : 1; } BF;
extern s32 Battle_GetListedAiAbilityValue(AiQueuedAbilityStatePrefixView *aiContext, u32 abilityId);
extern s32 Unit_CalculateAbilityCost(u32 unit, u32 abilityId);
extern u8 *Battle_GetContext(void);
extern AiQueuedAbilityCommandView *Battle_FindFreeActionCommand(u8 *battleContext);
extern void Battle_AppendActionCommand(u8 *battleContext, AiQueuedAbilityCommandView *actionCommand);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(u32 abilityId);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, s32 weaponId, u32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern void Dir_ShufflePositions(u8 *tilePairs, s32 tileCount);
extern AiQueuedAbilityRecordPrefixView *AbilityData_GetRecord(u32 abilityId);
extern u32 Unit_GetRandomStockItem(u32 unit);
extern u32 Battle_GetAiAbilityEvaluationFlags(AiQueuedAbilityStatePrefixView *aiContext);
extern s32 Ability_AllowsAiReferenceAbilityComparison(u32 abilityId);
extern s32 Unit_GetNthWeapon(u32 unit, s32 weaponIndex);
extern u8 *Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern s32 Battle_FindAiActionCandidateIndexByKey(AiQueuedAbilityStatePrefixView *aiContext, s32 targetUnit);
extern AiQueuedAbilityCandidatePrefixView *Battle_GetAiActionCandidateByIndex(AiQueuedAbilityStatePrefixView *aiContext, s32 candidateIndex);
extern s32 Battle_FindNextAiActionCandidateForUnit(AiQueuedAbilityStatePrefixView *aiContext, s32 candidateIndex, s32 targetUnit);
s32 Battle_QueueAiAbilityAction(AiQueuedAbilityStatePrefixView *aiContext, u32 abilityId, u32 targetTileX, u32 targetTileY)
{
    s32 listedAbilityValue, abilityCost;
    AiQueuedAbilityCommandView *queuedCommand;
    u8 *targetTileCandidates;
    listedAbilityValue = Battle_GetListedAiAbilityValue(aiContext, abilityId);
    abilityCost = Unit_CalculateAbilityCost(aiContext->actingUnit, abilityId);
    if (abilityCost != 0) {
        s32 remainingBudgetAfterCost = aiContext->remainingCostBudget - abilityCost;
        if (remainingBudgetAfterCost < 0) remainingBudgetAfterCost = 0;
        aiContext->remainingCostBudget = remainingBudgetAfterCost;
    }
    queuedCommand = Battle_FindFreeActionCommand(Battle_GetContext());
    queuedCommand->b1b |= 1;
    Battle_AppendActionCommand(Battle_GetContext(), queuedCommand);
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
        targetTileCandidates = (u8 *)aiContext + 8 + 0x10000;
        targetTileCount = Battle_BuildAbilityTileList(targetTileCandidates, aiContext->actingUnit, 0, abilityId, 0, sourceTileX, sourceTileY, (s8)sourceTileX, (s8)sourceTileY);
        if (targetTileCount != 0) {
            Dir_ShufflePositions(targetTileCandidates, targetTileCount);
            queuedCommand->targetTileX = targetTileCandidates[0];
            queuedCommand->targetTileY = targetTileCandidates[1];
        }
    }
    queuedCommand->selectionKind = AbilityData_GetRecord(queuedCommand->abilityId)->p[0xf];
    if (queuedCommand->selectionKind == 6) *(u16 *)&queuedCommand->selectionArgument = Unit_GetRandomStockItem(aiContext->actingUnit);
    if (aiContext->ha & 4) {
        queuedCommand->selectionKind = 9;
        goto end;
    }
    if ((Battle_GetAiAbilityEvaluationFlags(aiContext) & 0x40) == 0) goto end;
    if ((aiContext->ha & 8) == 0) goto end;
    if (Ability_AllowsAiReferenceAbilityComparison(abilityId) == 0) goto end;
    {
        s32 affectedTileCount;
        u32 savedTileX;
        u32 savedTileY;
        u8 *affectedTiles;
        s32 affectedTileIndex;
        s32 candidateFlagCheckPassed;
        s32 candidateIndex;
        u8 *battleSlot;
        s32 targetUnit;
        s32 weaponId;
        AiQueuedCommandPositionPrefixView *queuedCommandCursor;
        AiQueuedAbilityCandidatePrefixView *actionCandidate;
        affectedTiles = (u8 *)aiContext + 8 + 0x10000;
        weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
        affectedTileCount = Battle_BuildAbilityTileList(affectedTiles, aiContext->actingUnit, weaponId, abilityId, 1, targetTileX, targetTileY, (s8)targetTileX, (s8)targetTileY);
        candidateFlagCheckPassed = 1;
        battleSlot = Unit_GetProperty(aiContext->actingUnit, 1);
        savedTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e) & 0xff;
        savedTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f) & 0xff;
        queuedCommandCursor = *(AiQueuedCommandPositionPrefixView **)(Battle_GetContext() + 0xc000 + 0x92c);
        goto c0;
    b0:
        if (queuedCommandCursor->selectionResult == 0x40000000) {
            battleSlot[8] = queuedCommandCursor->targetTileX;
            battleSlot[9] = queuedCommandCursor->targetTileY;
        }
        queuedCommandCursor = *(AiQueuedCommandPositionPrefixView **)queuedCommandCursor;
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
        battleSlot[8] = savedTileX;
        battleSlot[9] = savedTileY;
        if (candidateFlagCheckPassed != 0) queuedCommand->selectionKind = 2;
    }
    end:
    return 1;
}
