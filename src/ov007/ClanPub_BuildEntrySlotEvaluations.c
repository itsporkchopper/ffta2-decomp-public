#include "entry_data.h"
#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_BuildEntryEvaluationThresholds(u16 *out, u32 entryId);
extern u8 ClanPub_CalculateLeadSlotEvaluationValue(u32 unit, u32 entryId);
extern u32 ClanPub_CalculateLeadSlotEvaluationRatio(u32 unit, u32 entryId);
extern u8 ClanPub_GetLeadSlotEvaluationComparisonByte(u32 unit);
extern BOOL ClanPub_AreSlotThresholdsMet(ClanPubSlotEvaluation *slotEvaluation, u16 *thresholds);
extern BOOL ClanPub_DoesLeadSlotMeetScaledEntryThreshold(ClanPubSlotEvaluation *leadSlotEvaluation, u32 entryId);
extern u8 ClanPub_GetMemberSlotEvaluationComparisonByte(u32 unit);
extern u8 ClanPub_CalculateMemberSlotEvaluationValue(u32 unit, u32 entryId);
extern u32 _ffltu(u32 a);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _fdiv(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u16 ClanPub_GetEntryEvaluationScale(MenuEntryDefinition *entryMetadata, u32 scaleColumn);
extern s32 ClanPub_CalculateAdjustedGrowthStage(u32 unit, u32 entryId, s32 flag);
const u8 gClanPubSlotEvaluationThresholds[12] = {
    0, 3, 5, 7,
    0, 2, 4, 6,
    0, 1, 3, 5,
};
const u32 gClanPubSlotEvaluationWeights[4] = { 0x3f99999a, 0x3f800000, 0x3f4ccccd, 0x3f19999a };

#pragma opt_strength_reduction off
void ClanPub_BuildEntrySlotEvaluations(ClanPubEntryEvaluation *evaluation, u32 entryId, u32 *slotUnits, u32 countInput)
{
    MenuEntryDefinition *entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    u32 weightedSumBits = 0;
    u8 contributorCount = 0;
    ClanPubSlotEvaluation *slotEvaluation;
    u32 thresholdRowAddress;
    s32 slotIndex;
    s32 thresholdRowIndex, differenceScore, k, scaledEntryThreshold, y, thresholdIndex;
    BOOL thresholdsMet, scaledThresholdMet;
    if (countInput == 0) {
        return;
    }
    MI_CpuFill8(evaluation, 0, sizeof(ClanPubEntryEvaluation));
    ClanPub_BuildEntryEvaluationThresholds(evaluation->thresholds, entryId);
    evaluation->slots[0].unit = slotUnits[0];
    if (evaluation->slots[0].unit != 0) {
        evaluation->slots[0].evaluationValue = ClanPub_CalculateLeadSlotEvaluationValue(evaluation->slots[0].unit, entryId);
        evaluation->slots[0].leadEvaluationRatio = ClanPub_CalculateLeadSlotEvaluationRatio(evaluation->slots[0].unit, entryId);
        evaluation->slots[0].leadComparisonByte = ClanPub_GetLeadSlotEvaluationComparisonByte(evaluation->slots[0].unit);
        thresholdsMet = ClanPub_AreSlotThresholdsMet(&evaluation->slots[0], evaluation->thresholds);
        scaledThresholdMet = ClanPub_DoesLeadSlotMeetScaledEntryThreshold(&evaluation->slots[0], entryId);
        if (thresholdsMet != 0 && scaledThresholdMet != 0) {
            evaluation->slots[0].evaluationCode = 0;
        } else if (thresholdsMet != 0 || scaledThresholdMet != 0) {
            evaluation->slots[0].evaluationCode = 1;
        } else {
            evaluation->slots[0].evaluationCode = 2;
        }
        weightedSumBits = _fmul(_ffltu(evaluation->slots[0].evaluationValue), gClanPubSlotEvaluationWeights[evaluation->slots[0].evaluationCode]);
        contributorCount++;
    }
    slotIndex = 1;
    goto cond;
body:
    {
        slotEvaluation = &evaluation->slots[slotIndex];
        slotEvaluation->unit = slotUnits[slotIndex];
        if (slotEvaluation->unit == 0) {
            goto next;
        }
        slotEvaluation->memberComparisonByte = ClanPub_GetMemberSlotEvaluationComparisonByte(slotEvaluation->unit);
        slotEvaluation->evaluationValue = ClanPub_CalculateMemberSlotEvaluationValue(slotEvaluation->unit, entryId);
        slotEvaluation->evaluationCode = 1;
        if (evaluation->slots[0].unit == 0) {
            goto next;
        }
        thresholdRowIndex = evaluation->slots[0].leadComparisonByte - slotEvaluation->memberComparisonByte;
        if (thresholdRowIndex < 0) {
            thresholdRowIndex = -thresholdRowIndex;
        }
        k = Unit_GetProperty(evaluation->slots[0].unit, 0x10);
        thresholdRowIndex -= k / 2;
        if (thresholdRowIndex < 0) {
            thresholdRowIndex = 0;
        }
        if (thresholdRowIndex >= 3) {
            slotEvaluation->evaluationCode = 3;
        } else {
            y = evaluation->slots[0].evaluationValue - slotEvaluation->evaluationValue;
            if (y < 0) {
                y = -y;
            }
            differenceScore = y / 10;
            scaledEntryThreshold = entryMetadata->unk_02 * ClanPub_GetEntryEvaluationScale(entryMetadata, 1) / 100;
            y = ClanPub_CalculateAdjustedGrowthStage(slotEvaluation->unit, entryId, 0);
            if (scaledEntryThreshold - y > 0) {
                differenceScore += scaledEntryThreshold - y;
            }
            thresholdRowAddress = (u32)gClanPubSlotEvaluationThresholds + thresholdRowIndex * 4;
            thresholdIndex = 3;
            goto wc;
wb:
            if (differenceScore > *(u8 *)(thresholdIndex + thresholdRowAddress)) {
                goto wd;
            }
            thresholdIndex--;
wc:
            if (thresholdIndex >= 0) goto wb;
wd:
            if (thresholdIndex < 0) {
                thresholdIndex = 0;
            }
            slotEvaluation->evaluationCode = thresholdIndex;
        }
        weightedSumBits = _fadd(weightedSumBits, _fmul(_ffltu(slotEvaluation->evaluationValue), gClanPubSlotEvaluationWeights[slotEvaluation->evaluationCode]));
        contributorCount++;
    }
next:
    slotIndex++;
cond:
    if (slotIndex < CLAN_PUB_SLOT_COUNT) goto body;
    evaluation->contributorCount = contributorCount;
    evaluation->indicatorCount = entryMetadata->indicatorCount;
    if (contributorCount == 0) {
        return;
    }
    evaluation->averageValue = _ffixu(_fdiv(weightedSumBits, _ffltu(contributorCount)));
}
#pragma opt_strength_reduction reset
