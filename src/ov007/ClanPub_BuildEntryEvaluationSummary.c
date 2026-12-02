#pragma opt_lifetimes off
#include "entry_data.h"
#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 ClanPub_CalculateAverageSlotGrowthStage(ClanPubEntryEvaluation *evaluation);
extern BOOL ClanPub_AreCappedThresholdsMet(u16 *thresholds, s32 adjustment, s32 lim);
extern u32 _ffltu(u32 v);
extern u32 _fdiv(u32 a, u32 b);
extern u32 ClanPub_CalculateAdjustedGrowthStage(u32 unit, u32 entryId, s32 flag);
extern u32 _fflt(s32 v);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u16 ClanPub_GetEntryEvaluationScale(MenuEntryDefinition *entryMetadata, u8 *scaleColumn);
extern s32 _ffix(u32 a);
const u32 gClanPubSlotContributionWeights[4] = { 0x3f99999a, 0x3f800000, 0x3f4ccccd, 0x3f19999a };

typedef struct ClanPubEvaluationFlagRecordAccess {
    u8 pad[0x3a];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 rest[1];
} ClanPubEvaluationFlagRecordAccess;

#pragma opt_strength_reduction off
void ClanPub_BuildEntryEvaluationSummary(ClanPubEntryEvaluationSummary *evaluationSummary, u32 entryId, ClanPubEntryEvaluation *evaluation, ClanPubEvaluationFlagRecordAccess *flagRecords, u8 flagRecordCount)
{
    MenuEntryDefinition *entryMetadata;
    s32 i;
    s32 flag;
    u32 contributionBits;
    u32 weightedSumBits;
    u32 slotUnit;
    ClanPubSlotEvaluation *slotEvaluation;
    entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    MI_CpuFill8(evaluationSummary, 0, sizeof(ClanPubEntryEvaluationSummary));
    evaluationSummary->thresholdResult = ClanPub_AreCappedThresholdsMet(evaluation->thresholds, evaluation->averageValue, ClanPub_CalculateAverageSlotGrowthStage(evaluation)) ? 2 : 4;
    flag = 0;
    if (flagRecords != 0 && flagRecordCount != 0) {
        i = 0;
        goto c1;
b1:
        if (flagRecords[i].f1 == 0) {
            flag = 1;
            goto done1;
        }
        i++;
c1:
        if (i < flagRecordCount) goto b1;
done1:;
    }
    i = weightedSumBits = 0;
    goto c2;
b2:
    {
        slotEvaluation = &evaluation->slots[i];
        slotUnit = slotEvaluation->unit;
        if (slotUnit != 0) {
            contributionBits = _fdiv(_ffltu(evaluation->contributorCount), _ffltu(evaluation->indicatorCount));
            contributionBits = _fmul(contributionBits, _fflt(ClanPub_CalculateAdjustedGrowthStage(slotUnit, entryId, i == 0)));
            contributionBits = _fmul(contributionBits, gClanPubSlotContributionWeights[slotEvaluation->evaluationCode]);
            weightedSumBits = _fadd(weightedSumBits, contributionBits);
        }
    }
    i++;
c2:
    if (i < CLAN_PUB_SLOT_COUNT) goto b2;
    evaluationSummary->score = _ffixu(_fdiv(weightedSumBits, _ffltu(evaluation->contributorCount)));
    if (evaluation->slots[0].unit != 0) {
        evaluationSummary->score += Unit_GetProperty(evaluation->slots[0].unit, 0x10);
    }
    evaluationSummary->rankResult = 0;
    if (flag != 0) {
        s32 comparisonThreshold = _ffix(_fdiv(_fflt(entryMetadata->unk_02 * ClanPub_GetEntryEvaluationScale(entryMetadata, (u8 *)1)), 0x42c80000));
        if (evaluationSummary->score >= comparisonThreshold) {
            evaluationSummary->rankResult = 2;
        } else {
            evaluationSummary->rankResult = 4;
        }
    }
    switch (evaluationSummary->thresholdResult) {
    case 3:
        if (evaluationSummary->rankResult == 4) {
            evaluationSummary->resultCode = 6;
        } else {
            evaluationSummary->resultCode = 3;
        }
        break;
    case 2:
        if (evaluationSummary->rankResult == 4) {
            evaluationSummary->resultCode = 6;
        } else {
            evaluationSummary->resultCode = 2;
        }
        break;
    case 4:
    default:
        if (evaluationSummary->rankResult == 2) {
            evaluationSummary->resultCode = 5;
        } else {
            evaluationSummary->resultCode = 4;
        }
        break;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
