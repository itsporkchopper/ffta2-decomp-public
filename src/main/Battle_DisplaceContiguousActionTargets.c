#include "battle_action.h"

extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *, BattleActionResult *);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *, BattleUnitResult *);
extern void Dir_GetDelta(u32, u8 *, u8 *);
extern s32 Battle_CollectContiguousUnitsAlongTileStep(void *, s32, s32 *, s32, s32, s32);
extern s32 Battle_CompactAndSortDisplacementUnits(s32 *, s32, s32, s32);
extern s32 Battle_ApplyUnitResultTileDisplacement(void *, BattleUnitResult *, s32, s32, s32);
extern void Battle_QueueUnitTileInteractions(void *, void *, s32);
extern void Battle_CancelQueuedUnitStateChanges(void *, s32);
extern BattleUnitResult *Battle_AppendUnitResultNode(BattleActionResult *, s32, s32);
extern u8 *Unit_GetProperty(s32, s32);
extern s32 Battle_ProcessQueuedUnitTileInteractions(void *, void *, void *, u32);

#pragma opt_lifetimes off
s32 Battle_DisplaceContiguousActionTargets(u8 *battleContext, BattleActionList *resultListOwner, u8 *resultWorkContext, u32 previewMode)
{
    s32 displacementResult;
    s32 primaryUnitResultCount;
    s32 i;
    BattleUnitResult *primaryUnitResultNode;
    s32 displacedUnitCount;
    BattleActionResult *lastActionResultNode;
    BattleUnitResult *unitResultNode;
    u8 tileDelta[2];
    s32 displacedUnits[12];
    BattleUnitResult *primaryUnitResultNodes[12];

    lastActionResultNode = Battle_GetActionResultList(resultListOwner);
    for (;;) {
        if (Battle_GetNextActionResultNode(resultListOwner, lastActionResultNode) == 0) break;
        lastActionResultNode = Battle_GetNextActionResultNode(resultListOwner, lastActionResultNode);
    }
    primaryUnitResultCount = 0;
    primaryUnitResultNode = Battle_GetPrimaryActionUnitList(lastActionResultNode);
    goto c1;
b1:
    primaryUnitResultNodes[primaryUnitResultCount] = primaryUnitResultNode;
    primaryUnitResultCount++;
    primaryUnitResultNode = Battle_GetNextActionUnitEntry(lastActionResultNode, primaryUnitResultNode);
c1:
    if (primaryUnitResultCount < 12 && primaryUnitResultNode != 0) goto b1;
    Dir_GetDelta(lastActionResultNode->facingDirection, &tileDelta[1], &tileDelta[0]);
    displacedUnitCount = 0;
    i = 0;
    goto c2;
b2:
    displacedUnitCount += Battle_CollectContiguousUnitsAlongTileStep(battleContext, primaryUnitResultNodes[i]->unit, &displacedUnits[displacedUnitCount], 12 - displacedUnitCount, (s8)tileDelta[1], (s8)tileDelta[0]);
    i++;
c2:
    if (i < primaryUnitResultCount) goto b2;
    displacedUnitCount = Battle_CompactAndSortDisplacementUnits(displacedUnits, displacedUnitCount, lastActionResultNode->actingUnit, lastActionResultNode->facingDirection);
    i = 0;
    goto c3;
b3:
    {
        unitResultNode = primaryUnitResultNodes[i];
        displacementResult = Battle_ApplyUnitResultTileDisplacement(battleContext, unitResultNode, lastActionResultNode->actingUnit, (s8)tileDelta[1], (s8)tileDelta[0]);
        Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, unitResultNode->unit);
        if (displacementResult != 0) Battle_CancelQueuedUnitStateChanges(resultWorkContext, unitResultNode->unit);
    }
    i++;
c3:
    if (i < primaryUnitResultCount) goto b3;
    i = 0;
    goto c4;
b4:
    {
        unitResultNode = Battle_AppendUnitResultNode(lastActionResultNode, 0, 0);
        unitResultNode->unit = displacedUnits[i];
        unitResultNode->presentationCount = 1;
        displacementResult = Battle_ApplyUnitResultTileDisplacement(battleContext, unitResultNode, lastActionResultNode->actingUnit, (s8)tileDelta[1], (s8)tileDelta[0]);
        Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, unitResultNode->unit);
        if (displacementResult != 0) Battle_CancelQueuedUnitStateChanges(resultWorkContext, displacedUnits[i]);
    }
    i++;
c4:
    if (i < displacedUnitCount) goto b4;
    Unit_GetProperty(lastActionResultNode->actingUnit, 1)[8] += (s8)tileDelta[1];
    Unit_GetProperty(lastActionResultNode->actingUnit, 1)[9] += (s8)tileDelta[0];
    Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, lastActionResultNode->actingUnit);
    return Battle_ProcessQueuedUnitTileInteractions(resultListOwner, battleContext, resultWorkContext, previewMode);
}
