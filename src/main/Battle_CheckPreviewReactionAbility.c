#include "types.h"
extern s32 Battle_CheckReactionAbilityFromUnitFlags(s32 actingUnit, s32 reactingUnit, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, u16 abilityId, u16 *reactionAbilityIdOut);
extern u32 BattleResult_GetOutcomeFlags(void *previewResults, s32 resultCount);
extern s32 Ability_UsesCurrentUnitFlagsForReactionCheck(u32 reactionAbilityId);
extern s32 Ability_RequiresFirstValueChannelReactionPreviewGate(u32 reactionAbilityId);
extern s32 Ability_UsesDualPositiveValueReaction(u32 reactionAbilityId);
extern u32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void MI_CpuCopy8(u32 sourceAddress, void *destination, s32 byteCount);
extern s32 Battle_CheckReactionAbilityWithFlagSet(s32 actingUnit, s32 reactingUnit, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, u16 abilityId, u16 *reactionAbilityIdOut, u32 *unitFlagBits);
typedef struct { u32 pad : 10; u32 b10 : 1; } ReactionPreviewResultMetadataView;
typedef struct { u32 w[4]; u32 unitFlagRemovalBits[3]; u32 unitFlagAdditionBits[3]; ReactionPreviewResultMetadataView effectMetadata; } ReactionPreviewEffectResultView;
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off


s32 Battle_CheckPreviewReactionAbility(ReactionPreviewEffectResultView *previewResults, s32 previewResultCount, s32 actingUnit, s32 reactingUnit, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, u16 abilityId, u16 *reactionAbilityIdOut)
{
    u32 outcomeFlags;
    s32 reactingUnitArgument;
    ReactionPreviewEffectResultView *currentPreviewResult;
    u32 outcomeClassBits;
    u32 previewUnitFlagBits[3];
    s32 reactingUnitForChecks;
    s32 previewResultIndex;
    u32 currentFlagWord;
    u32 flagWordIndex;
    s32 reactionEligible;
    s32 actingUnitForChecks;
    s32 actingUnitArgument;
    s8 reactionTargetTileY;
    s8 reactionTargetTileX;
    s32 reactionAbilityOffset;
    reactionTargetTileX = targetTileX;
    reactionTargetTileY = targetTileY;
    actingUnitForChecks = actingUnit;
    reactingUnitForChecks = reactingUnit;
    actingUnitArgument = actingUnitForChecks;
    reactingUnitArgument = reactingUnitForChecks;
    reactionEligible = Battle_CheckReactionAbilityFromUnitFlags(actingUnitArgument, reactingUnitArgument, sourceTileX, sourceTileY, reactionTargetTileX, reactionTargetTileY, abilityId, reactionAbilityIdOut);
    outcomeFlags = BattleResult_GetOutcomeFlags(previewResults, previewResultCount);
    if (Ability_UsesCurrentUnitFlagsForReactionCheck(*reactionAbilityIdOut) == 0) {
        MI_CpuCopy8(Unit_GetProperty(reactingUnitForChecks, 0x27), previewUnitFlagBits, 12);
        previewResultIndex = 0;
        goto c1;
b1:     currentPreviewResult = &previewResults[previewResultIndex];
        flagWordIndex = 0;
        goto c2;
b2:     currentFlagWord = previewUnitFlagBits[flagWordIndex];
        previewUnitFlagBits[flagWordIndex] = currentFlagWord & ~previewResults[previewResultIndex].unitFlagRemovalBits[flagWordIndex];
        flagWordIndex++;
c2:     if (flagWordIndex < 3) goto b2;
        previewResultIndex++;
c1:     if (previewResultIndex < previewResultCount) goto b1;
        actingUnitArgument = actingUnitForChecks;
        reactingUnitArgument = reactingUnitForChecks;
        reactionEligible = Battle_CheckReactionAbilityWithFlagSet(actingUnitArgument, reactingUnitArgument, sourceTileX, sourceTileY, reactionTargetTileX, reactionTargetTileY, abilityId, reactionAbilityIdOut, previewUnitFlagBits);
    }
    if (reactionEligible != 0) {
        reactionAbilityOffset = *reactionAbilityIdOut;
        outcomeClassBits = outcomeFlags & 7;
        reactionAbilityOffset -= 0x36;
        reactionAbilityOffset -= 0x300;
        switch (reactionAbilityOffset) {
        case 12:
            if (!((outcomeFlags & 0x100) && outcomeClassBits == 1)) {
                reactionEligible = 0;
                break;
            }
            reactionEligible = 0;
            previewResultIndex = 0;
            goto c3;
b3:         if (previewResults[previewResultIndex].effectMetadata.b10) { reactionEligible = 1; break; }
            previewResultIndex++;
c3:         if (previewResultIndex < previewResultCount) goto b3;
            outcomeFlags = outcomeFlags;
            break;
        case 0: case 1: case 2: case 11: case 13: case 16: case 18: case 20: case 21: case 22:
            if (outcomeFlags & 0x1000) reactionEligible = 0;
            break;
        default:
            break;
        }
    }
    if (reactionEligible != 0) {
        if (Ability_RequiresFirstValueChannelReactionPreviewGate(*reactionAbilityIdOut) != 0 || Ability_UsesDualPositiveValueReaction(*reactionAbilityIdOut) != 0) {
            if ((outcomeFlags & 7) != 1 || (outcomeFlags & 0x100) == 0) reactionEligible = 0;
            if (Ability_UsesDualPositiveValueReaction(*reactionAbilityIdOut) != 0 && (outcomeFlags & 0x40)) reactionEligible = 1;
        }
    }
    return reactionEligible;
}
