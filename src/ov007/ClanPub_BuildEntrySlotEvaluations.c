#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_BuildEntryEvaluationThresholds(u8 *out, u32 id);
extern u8 ClanPub_CalculateLeadSlotEvaluationValue(u32 a, u32 id);
extern u32 ClanPub_CalculateLeadSlotEvaluationRatio(u32 a, u32 id);
extern u8 ClanPub_GetLeadSlotEvaluationComparisonByte(u32 a);
extern BOOL ClanPub_AreSlotThresholdsMet(u8 *r, u8 *q);
extern BOOL ClanPub_DoesLeadSlotMeetScaledEntryThreshold(u8 *r, u32 id);
extern u8 ClanPub_GetMemberSlotEvaluationComparisonByte(u32 a);
extern u8 ClanPub_CalculateMemberSlotEvaluationValue(u32 a, u32 id);
extern u32 _ffltu(u32 a);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _fdiv(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *a, u32 b);
extern s32 ClanPub_CalculateAdjustedGrowthStage(u32 a, u32 id, s32 flag);
extern u32 gClanPubSlotEvaluationWeights[];
extern u8 gClanPubSlotEvaluationThresholds[];

#pragma opt_strength_reduction off
void ClanPub_BuildEntrySlotEvaluations(u8 *evaluation, u32 entryId, u32 *slotUnits, u32 countInput)
{
    u8 *entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    u32 weightedSumBits = 0;
    u8 contributorCount = 0;
    u8 *slotEvaluation;
    u32 thresholdRowAddress;
    s32 slotIndex;
    s32 thresholdRowIndex, d, k, x, y, thresholdIndex;
    BOOL a, b;
    if (countInput == 0) {
        return;
    }
    MI_CpuFill8(evaluation, 0, 0x54);
    ClanPub_BuildEntryEvaluationThresholds(evaluation + 0x4c, entryId);
    *(u32 *)evaluation = slotUnits[0];
    if (*(u32 *)evaluation != 0) {
        evaluation[8] = ClanPub_CalculateLeadSlotEvaluationValue(*(u32 *)evaluation, entryId);
        *(u32 *)(evaluation + 4) = ClanPub_CalculateLeadSlotEvaluationRatio(*(u32 *)evaluation, entryId);
        evaluation[9] = ClanPub_GetLeadSlotEvaluationComparisonByte(*(u32 *)evaluation);
        a = ClanPub_AreSlotThresholdsMet(evaluation, evaluation + 0x4c);
        b = ClanPub_DoesLeadSlotMeetScaledEntryThreshold(evaluation, entryId);
        if (a != 0 && b != 0) {
            evaluation[0xb] = 0;
        } else if (a != 0 || b != 0) {
            evaluation[0xb] = 1;
        } else {
            evaluation[0xb] = 2;
        }
        weightedSumBits = _fmul(_ffltu(evaluation[8]), gClanPubSlotEvaluationWeights[evaluation[0xb]]);
        contributorCount++;
    }
    slotIndex = 1;
    goto cond;
body:
    {
        slotEvaluation = evaluation + slotIndex * 12;
        *(u32 *)slotEvaluation = slotUnits[slotIndex];
        if (*(u32 *)slotEvaluation == 0) {
            goto next;
        }
        slotEvaluation[0xa] = ClanPub_GetMemberSlotEvaluationComparisonByte(*(u32 *)slotEvaluation);
        slotEvaluation[8] = ClanPub_CalculateMemberSlotEvaluationValue(*(u32 *)slotEvaluation, entryId);
        slotEvaluation[0xb] = 1;
        if (*(u32 *)evaluation == 0) {
            goto next;
        }
        thresholdRowIndex = evaluation[9] - slotEvaluation[0xa];
        if (thresholdRowIndex < 0) {
            thresholdRowIndex = -thresholdRowIndex;
        }
        k = Unit_GetProperty(*(u32 *)evaluation, 0x10);
        thresholdRowIndex -= k / 2;
        if (thresholdRowIndex < 0) {
            thresholdRowIndex = 0;
        }
        if (thresholdRowIndex >= 3) {
            slotEvaluation[0xb] = 3;
        } else {
            y = evaluation[8] - slotEvaluation[8];
            if (y < 0) {
                y = -y;
            }
            d = y / 10;
            x = entryMetadata[2] * ClanPub_GetEntryEvaluationScale(entryMetadata, 1) / 100;
            y = ClanPub_CalculateAdjustedGrowthStage(*(u32 *)slotEvaluation, entryId, 0);
            if (x - y > 0) {
                d += x - y;
            }
            thresholdRowAddress = (u32)gClanPubSlotEvaluationThresholds + thresholdRowIndex * 4;
            thresholdIndex = 3;
            goto wc;
wb:
            if (d > *(u8 *)(thresholdIndex + thresholdRowAddress)) {
                goto wd;
            }
            thresholdIndex--;
wc:
            if (thresholdIndex >= 0) goto wb;
wd:
            if (thresholdIndex < 0) {
                thresholdIndex = 0;
            }
            slotEvaluation[0xb] = thresholdIndex;
        }
        weightedSumBits = _fadd(weightedSumBits, _fmul(_ffltu(slotEvaluation[8]), gClanPubSlotEvaluationWeights[slotEvaluation[0xb]]));
        contributorCount++;
    }
next:
    slotIndex++;
cond:
    if (slotIndex < 6) goto body;
    evaluation[0x48] = contributorCount;
    evaluation[0x49] = entryMetadata[0x29];
    if (contributorCount == 0) {
        return;
    }
    *(u16 *)(evaluation + 0x4a) = _ffixu(_fdiv(weightedSumBits, _ffltu(contributorCount)));
}
#pragma opt_strength_reduction reset
