#include "types.h"

typedef struct AiActionSelectionCandidatePrefixView {
    struct AiActionSelectionCandidatePrefixView *next;
    u8 pad[0xc];
    s32 targetUnit;
    s32 score;
    u32 evaluatedOutcomeFlags;
    u32 baselineOutcomeFlags;
    u32 candidateFlags;
    u16 abilityId;
} AiActionSelectionCandidatePrefixView;
typedef struct { u8 pad[4]; u8 sourceTileX; u8 sourceTileY; } AiActionSelectionSourceTilePrefixView;

extern s32 Battle_FindAiActionCandidateIndexByKey(AiActionSelectionSourceTilePrefixView *, s32);
extern AiActionSelectionCandidatePrefixView *Battle_GetAiActionCandidateByIndex(AiActionSelectionSourceTilePrefixView *, s32);
extern s32 Battle_FindNextAiActionCandidateForUnit(AiActionSelectionSourceTilePrefixView *, s32, s32);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(AiActionSelectionSourceTilePrefixView *, u32, s32, s32, s32, s32, u8 *, u8 *, u8 *);

#pragma opt_propagation off
s32 Battle_SelectAiActionForTargetUnit(AiActionSelectionSourceTilePrefixView *aiContext, s32 targetUnit, s32 secondarySortMode, u32 *selectedAbilityIdOut, s32 targetTileOutAddress, u8 *originTileOut, s32 pg, s32 ph)
{
    u8 originAndFallbackTiles[4];
    s32 lh;
    s32 candidateIndex;
    s32 selectionResult;
    s32 forwardedTargetTileOutAddress;
    s32 lg;
    AiActionSelectionCandidatePrefixView *actionCandidate;
    u8 fallbackTileX;
    u8 fallbackTileY;
    u32 evaluatedOutcomeFlags;
    u32 f7;
    originAndFallbackTiles[3] = 0xff;
    originAndFallbackTiles[2] = 0xff;
    originAndFallbackTiles[0] = aiContext->sourceTileX;
    originAndFallbackTiles[1] = aiContext->sourceTileY;
    candidateIndex = Battle_FindAiActionCandidateIndexByKey(aiContext, targetUnit);
    lh = ph;
    lg = pg;
    forwardedTargetTileOutAddress = targetTileOutAddress;
    goto cond;
body:
    actionCandidate = Battle_GetAiActionCandidateByIndex(aiContext, candidateIndex);
    if (actionCandidate->score <= 0) goto after;
    if ((actionCandidate->candidateFlags & 0x108) != 0) goto next;
    evaluatedOutcomeFlags = actionCandidate->evaluatedOutcomeFlags;
    f7 = evaluatedOutcomeFlags & 7;
    if (lg != 0) {
        if (f7 == 1) goto next;
        if (lh == 0) {
            if (f7 != 2) goto next;
            if ((evaluatedOutcomeFlags & 0x100) == 0) goto next;
        } else {
            if ((evaluatedOutcomeFlags & 0x40) != 0) goto next;
            if ((evaluatedOutcomeFlags & 0x10) != 0) goto next;
            if ((evaluatedOutcomeFlags & 0x400) != 0) goto next;
        }
    } else {
        if (f7 == 2) goto next;
        if (lh == 0) {
            if (f7 == 1 && (evaluatedOutcomeFlags & 0x100) == 0) goto next;
        } else {
            if ((evaluatedOutcomeFlags & 0x80) != 0) goto next;
        }
    }
    selectionResult = Battle_SelectAiAbilityTargetPositionAndMarkFailure(aiContext, actionCandidate->abilityId, targetUnit, 6, secondarySortMode, forwardedTargetTileOutAddress, originTileOut, &originAndFallbackTiles[0], &originAndFallbackTiles[2]);
    if (selectionResult < -1) return 0;
    if (selectionResult != -1 && selectionResult != 0) {
        *selectedAbilityIdOut = actionCandidate->abilityId;
        return selectionResult;
    }
next:
    candidateIndex = Battle_FindNextAiActionCandidateForUnit(aiContext, candidateIndex, targetUnit);
cond:
    if (candidateIndex >= 0) goto body;
after:
    fallbackTileX = originAndFallbackTiles[2];
    if (fallbackTileX == 0xff || originTileOut == 0) return 0;
    fallbackTileY = originAndFallbackTiles[3];
    originTileOut[0] = fallbackTileX;
    originTileOut[1] = fallbackTileY;
    return 3;
}
