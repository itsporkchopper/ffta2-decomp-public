#pragma opt_lifetimes off
#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 ClanPub_CalculateAverageSlotGrowthStage(u8 *e);
extern BOOL ClanPub_AreCappedThresholdsMet(u16 *p, s32 a, s32 lim);
extern u32 _ffltu(u32 v);
extern u32 _fdiv(u32 a, u32 b);
extern u32 ClanPub_CalculateAdjustedGrowthStage(u32 a, u32 id, s32 flag);
extern u32 _fflt(s32 v);
extern u32 _fmul(u32 a, u32 b);
extern u32 _fadd(u32 a, u32 b);
extern u32 _ffixu(u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *a, u8 *b);
extern s32 _ffix(u32 a);
extern u32 gClanPubSlotContributionWeights[];

typedef struct ClanPubEvaluationFlagRecordAccess {
    u8 pad[0x3a];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 rest[1];
} ClanPubEvaluationFlagRecordAccess;

#pragma opt_strength_reduction off
void ClanPub_BuildEntryEvaluationSummary(u8 *out, u32 id, u8 *entry, ClanPubEvaluationFlagRecordAccess *flagRecords, u8 flagRecordCount)
{
    u8 *entryMetadata;
    s32 i;
    s32 flag;
    u32 contributionBits;
    u32 weightedSumBits;
    u32 slotUnit;
    u8 *slot;
    entryMetadata = SystemData_GetMenuEntryDefinition(id);
    MI_CpuFill8(out, 0, 6);
    out[2] = ClanPub_AreCappedThresholdsMet((u16 *)(entry + 0x4c), *(u16 *)(entry + 0x4a), ClanPub_CalculateAverageSlotGrowthStage(entry)) ? 2 : 4;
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
        slot = entry + i * 12;
        slotUnit = *(u32 *)slot;
        if (slotUnit != 0) {
            contributionBits = _fdiv(_ffltu(entry[0x48]), _ffltu(entry[0x49]));
            contributionBits = _fmul(contributionBits, _fflt(ClanPub_CalculateAdjustedGrowthStage(slotUnit, id, i == 0)));
            contributionBits = _fmul(contributionBits, gClanPubSlotContributionWeights[slot[0xb]]);
            weightedSumBits = _fadd(weightedSumBits, contributionBits);
        }
    }
    i++;
c2:
    if (i < 6) goto b2;
    *(u16 *)out = _ffixu(_fdiv(weightedSumBits, _ffltu(entry[0x48])));
    if (*(u32 *)entry != 0) {
        *(u16 *)out += Unit_GetProperty(*(u32 *)entry, 0x10);
    }
    out[3] = 0;
    if (flag != 0) {
        s32 comparisonThreshold = _ffix(_fdiv(_fflt(entryMetadata[2] * ClanPub_GetEntryEvaluationScale(entryMetadata, (u8 *)1)), 0x42c80000));
        if (*(u16 *)out >= comparisonThreshold) {
            out[3] = 2;
        } else {
            out[3] = 4;
        }
    }
    switch (out[2]) {
    case 3:
        if (out[3] == 4) {
            out[4] = 6;
        } else {
            out[4] = 3;
        }
        break;
    case 2:
        if (out[3] == 4) {
            out[4] = 6;
        } else {
            out[4] = 2;
        }
        break;
    case 4:
    default:
        if (out[3] == 2) {
            out[4] = 5;
        } else {
            out[4] = 4;
        }
        break;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
