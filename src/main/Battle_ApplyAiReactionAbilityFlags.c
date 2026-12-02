#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern s32 Unit_HasRecordedReactionAbilityActivation(u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Ability_UsesCurrentUnitFlagsForReactionCheck(u32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32 actingUnit, u32 reactingUnit, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY, u32 abilityId, void *reactionAbilityIdOut);
extern s32 Battle_CheckReactionAbilityWithFlagSet(u32 actingUnit, u32 reactingUnit, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY, u32 abilityId, void *reactionAbilityIdOut, void *unitFlagBits);
extern void MI_CpuCopy8(u32 sourceAddress, void *destination, u32 byteCount);
extern u32 Unit_CalculateAbilityCost(u32 unit, u32 abilityId);
typedef struct { u8 p[0x10]; u32 unitFlagRemovalBits[3]; u8 pad[0x10]; } AbilityEffectResultView;
#include "battle_action.h"
#pragma opt_strength_reduction off

void Battle_ApplyAiReactionAbilityFlags(UnitAiRuntime *aiContext, AiActionCandidate *candidate, s32 unitComparisonResult, AbilityEffectResultView *effectResults, s32 resultCount)
{
    u32 previewUnitFlagBits[3];
    u16 reactionAbilityId;
    s32 i;
    u32 j;
    u32 equippedReactionAbilityId;
    if (unitComparisonResult != 0) {
        if (Unit_HasRecordedReactionAbilityActivation(candidate->targetUnit) == 0) return;
    }
    if (candidate->candidateFlags & 8) return;
    reactionAbilityId = Unit_GetProperty(candidate->targetUnit, 0x28);
    equippedReactionAbilityId = reactionAbilityId;
    if (equippedReactionAbilityId == 0) return;
    switch (equippedReactionAbilityId) {
    case 0x336: case 0x337: case 0x338: case 0x339:
    case 0x341: case 0x343: case 0x344: case 0x346:
    case 0x348: case 0x34a: case 0x34b: case 0x34c:
        return;
    default:
        break;
    }
    if (Ability_UsesCurrentUnitFlagsForReactionCheck(equippedReactionAbilityId) != 0) {
        if (Battle_CheckReactionAbilityFromUnitFlags(aiContext->actingUnit, candidate->targetUnit, 0xff, 0xff, -1, -1, candidate->abilityId, &reactionAbilityId) == 0) return;
    } else {
        MI_CpuCopy8(Unit_GetProperty(candidate->targetUnit, 0x27), previewUnitFlagBits, 0xc);
        i = 0;
        goto c0;
    b0:
        j = 0;
        goto c1;
    b1:
        previewUnitFlagBits[j] &= ~effectResults[i].unitFlagRemovalBits[j];
        j++;
    c1:
        if (j < 3) goto b1;
        i++;
    c0:
        if (i < resultCount) goto b0;
        if (Battle_CheckReactionAbilityWithFlagSet(aiContext->actingUnit, candidate->targetUnit, 0xff, 0xff, -1, -1, candidate->abilityId, &reactionAbilityId, previewUnitFlagBits) == 0) return;
    }
    switch (reactionAbilityId) {
    case 0x33c: case 0x33d: case 0x33f: case 0x349:
        candidate->candidateFlags |= 0x10;
        return;
    case 0x340: {
        u32 abilityCost = Unit_CalculateAbilityCost(candidate->targetUnit, candidate->abilityId);
        if (abilityCost <= Unit_GetProperty(candidate->targetUnit, 0x1f)) candidate->candidateFlags |= 0x20;
        return;
    }
    default:
        candidate->candidateFlags |= 8;
        candidate->evaluatedOutcomeFlags = 0;
        return;
    }
}
