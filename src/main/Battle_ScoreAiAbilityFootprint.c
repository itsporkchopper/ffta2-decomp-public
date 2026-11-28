#include "types.h"
typedef struct { u32 pad[8]; u32 candidateFlags; } AiFootprintCandidateFlagsPrefixView;
typedef struct { u32 pad[8]; u32 b0 : 1; u32 b1 : 1; } AiFootprintAbilityFlagsPrefixView;
extern AiFootprintAbilityFlagsPrefixView *AbilityData_GetRecord(u32 abilityId);
extern u32 Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u32 actorManager, u32 unit);
extern u32 Battle_FindFilteredUnitAtFootprintTile(u32 footprintReferenceUnit, u32 tileX, u32 tileY, u32 referenceTileX, u32 referenceTileY);
extern AiFootprintCandidateFlagsPrefixView *Battle_FindAiAbilityUnitRecord(u32 *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(u32 *aiContext, u32 abilityId, u32 targetUnit, AiFootprintCandidateFlagsPrefixView *abilityUnitRecord);
extern s32 Battle_PassesAiSelfTargetFootprintGate(u32 *aiContext, u32 unitActor, u8 *affectedTilePairs, u32 affectedTileCount);
extern s32 Unit_HaveDifferentUnitFlagsBit0(u32 firstUnit, u32 secondUnit);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 observedUnit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void Dir_GetDelta(s32 direction, s8 *deltaXOut, s8 *deltaYOut);
extern s32 abs(s32 value);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_ScoreAiAbilityFootprint(u32 *aiContext, u8 *affectedTilePairs, s32 affectedTileCount, u16 abilityId, u8 candidateTileX, u8 candidateTileY, u32 footprintReferenceUnit)
{
    u32 footprintLookupUnit;
    u32 actingUnitActor;
    s32 footprintScore;
    AiFootprintAbilityFlagsPrefixView *abilityRecord;
    u32 candidateX, candidateY;
    u32 affectedUnit;
    AiFootprintCandidateFlagsPrefixView *abilityUnitRecord;
    s32 affectedTileIndex;
    s32 unitScoreBonus, targetRecordDisallowed;
    s8 dx, dy, unitDirectionDeltaX, unitDirectionDeltaY;
    abilityRecord = AbilityData_GetRecord(abilityId);
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *aiContext);
    affectedTileIndex = footprintScore = 0;
    candidateX = candidateTileX;
    candidateY = candidateTileY;
    footprintLookupUnit = footprintReferenceUnit;
    goto cond;
body:
    {
        affectedUnit = Battle_FindFilteredUnitAtFootprintTile(footprintLookupUnit, affectedTilePairs[affectedTileIndex * 2], affectedTilePairs[affectedTileIndex * 2 + 1], candidateX, candidateY);
        if (affectedUnit == 0) goto next;
        abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiContext, abilityId, affectedUnit);
        if (abilityUnitRecord == 0) goto next;
        if (abilityUnitRecord->candidateFlags & 0x200) goto next;
        if (abilityUnitRecord->candidateFlags & 8) return 0;
        if (abilityRecord->b1 == 0 && affectedUnit == *aiContext) return 0;
        targetRecordDisallowed = Battle_IsAiAbilityTargetRecordAllowed(aiContext, abilityId, affectedUnit, abilityUnitRecord) == 0 ? 1 : 0;
        if (affectedUnit == *aiContext && targetRecordDisallowed) {
            if (Battle_PassesAiSelfTargetFootprintGate(aiContext, actingUnitActor, affectedTilePairs, affectedTileCount) == 0) return 0;
        }
        if (abilityUnitRecord->candidateFlags & 2) return 0;
        unitScoreBonus = 0;
        if (targetRecordDisallowed != 0) {
            if ((abilityUnitRecord->candidateFlags & 1) == 0 && (abilityUnitRecord->candidateFlags & 0x100) == 0) return 0;
            if (Unit_HaveDifferentUnitFlagsBit0(affectedUnit, *aiContext) != 0) {
                if (Unit_PassesObserverHiddenStateFilter(*aiContext, affectedUnit) == 0) goto next;
            }
            {
                u8 unitDirection = Unit_GetBattleSlotProperty(affectedUnit, 0x30);
                s32 tileOffsetDirection;
                dx = affectedTilePairs[affectedTileIndex * 2] - candidateX;
                dy = affectedTilePairs[affectedTileIndex * 2 + 1] - candidateY;
                tileOffsetDirection = Dir_FromDelta(dx, dy);
                if (tileOffsetDirection == unitDirection) {
                    unitScoreBonus = 3;
                } else {
                    Dir_GetDelta(tileOffsetDirection, &dx, &dy);
                    Dir_GetDelta(unitDirection, &unitDirectionDeltaX, &unitDirectionDeltaY);
                    if (!(dx == unitDirectionDeltaX && dy == unitDirectionDeltaY)) unitScoreBonus = 2;
                }
            }
        } else {
            if (abilityUnitRecord->candidateFlags & 1) return 0;
            if (Unit_HaveDifferentUnitFlagsBit0(affectedUnit, *aiContext) != 0) {
                if (Unit_PassesObserverHiddenStateFilter(*aiContext, affectedUnit) != 0) return 0;
            }
            unitScoreBonus = 1;
        }
        if (abilityUnitRecord != 0 && (abilityUnitRecord->candidateFlags & 0x10)) {
            s32 anchorTileDistanceX = abs(Unit_GetBattleSlotProperty(affectedUnit, 0x2e) - candidateX);
            s32 anchorTileDistanceY = abs(Unit_GetBattleSlotProperty(affectedUnit, 0x2f) - candidateY);
            if (anchorTileDistanceX + anchorTileDistanceY <= 2 && !(anchorTileDistanceX != 0 && anchorTileDistanceY != 0)) {
                if (abilityId != 0x31f) return 0;
                unitScoreBonus = 0;
            }
        }
        footprintScore = footprintScore + unitScoreBonus + 1;
    }
next:
    affectedTileIndex++;
cond:
    if (affectedTileIndex < affectedTileCount) goto body;
    return footprintScore;
}
