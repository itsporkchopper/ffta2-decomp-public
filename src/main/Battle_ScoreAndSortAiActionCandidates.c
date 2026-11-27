#include "types.h"
typedef struct ScoredAiActionCandidateView {
    struct ScoredAiActionCandidateView *next; u8 pad4[0xc]; u32 targetUnit; s32 score; u32 evaluatedOutcomeFlags; u32 baselineOutcomeFlags; u32 candidateFlags;
    u16 abilityId; s16 averageHitChance; s16 targetPrimaryValueEstimate; s16 targetSecondaryValueEstimate; s16 selfPrimaryValueEstimate; s16 selfSecondaryValueEstimate; u8 pad30[0x18];
} ScoredAiActionCandidateView;
typedef struct { ScoredAiActionCandidateView *candidateHead; } AiActionListHeadView;
typedef struct { u8 p[4]; u8 sourceTileX; u8 sourceTileY; } AiSourceTileView;
extern AiSourceTileView *gBattleCurrentUnitAiRuntime;
extern u32 Unit_TestFlag(u32 o, u32 n);
extern AiActionListHeadView *Battle_GetCurrentAiActionList(u32 *a);
extern s32 Ability_IsKindTen(u32 id);
extern s32 Rand_NextU16(void);
extern void Battle_ApplyRandomizedAiActionScorePolarity(void *a, ScoredAiActionCandidateView *e);
extern s32 Battle_CalculateAiActionSignedScoreComponent(u32 *a, ScoredAiActionCandidateView *e);
extern void Rand_GenerateScaledSignedOffsetPair(ScoredAiActionCandidateView *e, s32 *x, s32 *y);
extern u32 Unit_GetProperty(u32 o, u32 n);
extern u32 Unit_GetBattleSlotProperty(u32 o, u32 n);
extern s32 abs(s32 v);
extern s32 Battle_RollScaledAiActionScore(u32 *a, s32 n);
extern ScoredAiActionCandidateView *List_Remove(ScoredAiActionCandidateView *h, ScoredAiActionCandidateView *e);
extern ScoredAiActionCandidateView *List_Prepend(ScoredAiActionCandidateView *h, ScoredAiActionCandidateView *e);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, u32 sz, u32 n, void *cmp);
extern void Battle_CompareAiActionScoresDescending(void);
#pragma opt_loop_invariants off
static inline BOOL fl4(ScoredAiActionCandidateView *e) { return (Unit_GetProperty(e->targetUnit, 8) & 4) != 0; }

void Battle_ScoreAndSortAiActionCandidates(u32 *aiContext, u32 scoreModeAndFlags)
{
    ScoredAiActionCandidateView *candidatePointers[384];
    u32 fa;
    ScoredAiActionCandidateView *candidate;
    u32 maximumSecondaryResource;
    u32 sortWorkspace[25];
    u32 currentSecondaryResource;
    s32 primaryPercentScore;
    s32 distanceTargetTileY;
    s32 directPrimaryValueRoll;
    s32 signedAuxiliaryScore;
    s32 directSecondaryValueRoll;
    s32 inverseDistanceTargetTileY;
    s32 secondaryPercentScore;
    s32 ratioPrimaryValueRoll;
    s32 candidateCount;
    u32 currentPrimaryResource;
    s32 targetTileX;
    AiActionListHeadView *actionList;
    AiSourceTileView *sourceAiContext;
    s32 ratioSecondaryValueRoll;
    u32 scoreModeByte;
    u32 maximumPrimaryResource;

    fa = Unit_TestFlag(aiContext[0], 0x10);
    candidateCount = 0;
    scoreModeByte = (u8)scoreModeAndFlags;
    actionList = Battle_GetCurrentAiActionList(aiContext);
    candidate = actionList->candidateHead;
    goto cond;
body:
    {
        if (Ability_IsKindTen(candidate->abilityId) != 0) {
            candidate->score = 1;
            goto push;
        }
        switch (scoreModeByte) {
        case 0:
            candidate->score = Rand_NextU16() % 256 + 1;
            Battle_ApplyRandomizedAiActionScorePolarity(aiContext, candidate);
            break;
        case 1:
        case 2:
            switch (candidate->evaluatedOutcomeFlags & 7) {
            case 1:
            case 2:
                Rand_GenerateScaledSignedOffsetPair(candidate, &directPrimaryValueRoll, &directSecondaryValueRoll);
                candidate->score = directPrimaryValueRoll + directSecondaryValueRoll;
                break;
            case 0:
                candidate->score = Battle_CalculateAiActionSignedScoreComponent(aiContext, candidate);
                break;
            }
            if (scoreModeByte == 2) {
                if (candidate->score < 0) candidate->score = candidate->score << 8;
                candidate->score *= -1;
                if (candidate->candidateFlags & 1) candidate->score *= -1;
            } else {
                if (candidate->score > 0) candidate->score = candidate->score << 8;
                if (!(candidate->candidateFlags & 1)) candidate->score *= -1;
            }
            if (scoreModeAndFlags & 0x100) {
                if (fl4(candidate)) candidate->score = candidate->score << 8;
            }
            if (candidate->score == 0) candidate->score = -4000;
            break;
        case 3:
        case 4:
            Rand_GenerateScaledSignedOffsetPair(candidate, &ratioPrimaryValueRoll, &ratioSecondaryValueRoll);
            secondaryPercentScore = 0;
            primaryPercentScore = 0;
            if (scoreModeByte == 3) {
                maximumPrimaryResource = Unit_GetProperty(candidate->targetUnit, 0x1e);
                maximumSecondaryResource = Unit_GetProperty(candidate->targetUnit, 0x20);
                if (ratioPrimaryValueRoll != 0) primaryPercentScore = 100 * ratioPrimaryValueRoll / (s32)maximumPrimaryResource;
                if (ratioSecondaryValueRoll != 0) secondaryPercentScore = 100 * ratioSecondaryValueRoll / (s32)maximumSecondaryResource;
            } else {
                currentPrimaryResource = Unit_GetProperty(candidate->targetUnit, 0x1d);
                currentSecondaryResource = Unit_GetProperty(candidate->targetUnit, 0x1f);
                if (currentPrimaryResource != 0 && ratioPrimaryValueRoll != 0) primaryPercentScore = 100 * ratioPrimaryValueRoll / (s32)currentPrimaryResource;
                if (currentSecondaryResource != 0 && ratioSecondaryValueRoll != 0) secondaryPercentScore = 100 * ratioSecondaryValueRoll / (s32)currentSecondaryResource;
            }
            if (primaryPercentScore == 0 && ratioPrimaryValueRoll != 0) {
                if (ratioPrimaryValueRoll > 0) primaryPercentScore = 1; else primaryPercentScore = -1;
            }
            if (secondaryPercentScore == 0 && ratioSecondaryValueRoll != 0) {
                if (ratioSecondaryValueRoll > 0) secondaryPercentScore = 1; else secondaryPercentScore = -1;
            }
            signedAuxiliaryScore = 0;
            if (candidate->evaluatedOutcomeFlags & 0x40) signedAuxiliaryScore = Battle_RollScaledAiActionScore(aiContext, candidate->averageHitChance);
            else if (candidate->evaluatedOutcomeFlags & 0x80) signedAuxiliaryScore = -Battle_RollScaledAiActionScore(aiContext, candidate->averageHitChance);
            if (!(candidate->candidateFlags & 1)) {
                primaryPercentScore *= -1;
                secondaryPercentScore *= -1;
                signedAuxiliaryScore *= -1;
            }
            candidate->score = signedAuxiliaryScore + (primaryPercentScore + secondaryPercentScore);
            if (scoreModeAndFlags & 0x100) {
                if (fl4(candidate)) candidate->score = candidate->score << 8;
            }
            break;
        case 5:
            sourceAiContext = gBattleCurrentUnitAiRuntime;
            targetTileX = (u8)Unit_GetBattleSlotProperty(candidate->targetUnit, 0x2e);
            distanceTargetTileY = (u8)Unit_GetBattleSlotProperty(candidate->targetUnit, 0x2f);
            candidate->score = (s16)(abs(targetTileX - sourceAiContext->sourceTileX) + abs(distanceTargetTileY - sourceAiContext->sourceTileY));
            Battle_ApplyRandomizedAiActionScorePolarity(sourceAiContext, candidate);
            if (scoreModeAndFlags & 0x100) {
                if (fl4(candidate)) candidate->score = 0x400;
            }
            break;
        case 6:
            sourceAiContext = gBattleCurrentUnitAiRuntime;
            targetTileX = (u8)Unit_GetBattleSlotProperty(candidate->targetUnit, 0x2e);
            inverseDistanceTargetTileY = (u8)Unit_GetBattleSlotProperty(candidate->targetUnit, 0x2f);
            candidate->score = (s16)(0x400 - (abs(targetTileX - sourceAiContext->sourceTileX) + abs(inverseDistanceTargetTileY - sourceAiContext->sourceTileY)));
            Battle_ApplyRandomizedAiActionScorePolarity(sourceAiContext, candidate);
            if (scoreModeAndFlags & 0x100) {
                if (fl4(candidate)) candidate->score = 0x400;
            }
            break;
        case 7:
            candidate->score = 9999 - Unit_GetProperty(candidate->targetUnit, 0x1d);
            if (candidate->score > 0 && (scoreModeAndFlags & 0x100)) {
                if (fl4(candidate)) candidate->score = 0x2710;
            }
            Battle_ApplyRandomizedAiActionScorePolarity(aiContext, candidate);
            break;
        case 8:
            candidate->score = Unit_GetProperty(candidate->targetUnit, 0x1d);
            if (candidate->score > 0 && (scoreModeAndFlags & 0x100)) {
                if (fl4(candidate)) candidate->score = 0x2710;
            }
            Battle_ApplyRandomizedAiActionScorePolarity(aiContext, candidate);
            break;
        case 10:
            if (candidate->selfPrimaryValueEstimate >= 0) {
                candidate->score = -1;
            } else {
                candidate->score = abs(candidate->selfPrimaryValueEstimate);
                if (scoreModeAndFlags & 0x100) {
                    if (fl4(candidate)) candidate->score = 0x2710;
                }
            }
            break;
        default:
            break;
        }
        if (scoreModeAndFlags & 0x800) {
            if (candidate->score > 0 && candidate->targetPrimaryValueEstimate == 0) candidate->score = -1;
        }
        if (scoreModeAndFlags & 0x1000) {
            if (candidate->score > 0 && candidate->targetSecondaryValueEstimate == 0) candidate->score = -1;
        }
        if ((scoreModeAndFlags & 0x200) || (candidate->evaluatedOutcomeFlags & 0x800)) {
            if (candidate->score > 0) candidate->score = 0x2710;
        }
        if (scoreModeAndFlags & 0x400) {
            if (candidate->score > 0) candidate->score = Rand_NextU16() % candidate->score + 1;
        }
        if (candidate->candidateFlags & 0x20) {
            if (candidate->score > 0) {
                candidate->score = candidate->score >> 1;
                if (candidate->score == 0) candidate->score = 1;
            }
        }
        if (candidate->candidateFlags & 0x80) {
            if (candidate->score > 0) candidate->score = candidate->score * 2 + 0x1388;
        }
        if (fa != 0) {
            if (candidate->abilityId == 0x31f) {
                if (candidate->score > 0) candidate->score = 0x3a98;
            }
        }
    push:
        candidatePointers[candidateCount] = candidate;
        candidateCount++;
        actionList->candidateHead = List_Remove(actionList->candidateHead, candidate);
        candidate = actionList->candidateHead;
    }
cond:
    if (candidate != 0) goto body;
    Array_SortRecordsWithWorkspace(sortWorkspace, candidatePointers, 4, candidateCount, Battle_CompareAiActionScoresDescending);
    if (candidateCount == 0) return;
    {
        s32 rebuildIndex;
        rebuildIndex = candidateCount - 1;
        goto jc;
    jb:
        actionList->candidateHead = List_Prepend(actionList->candidateHead, candidatePointers[rebuildIndex]);
        rebuildIndex--;
    jc:
        if (rebuildIndex >= 0) goto jb;
    }
}
