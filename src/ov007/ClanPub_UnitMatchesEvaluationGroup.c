#pragma opt_lifetimes off
#include "types.h"
#pragma opt_loop_invariants off

typedef struct EvaluationGroupCompatibilityRecord {
    u32 evaluationGroupId;
    u32 count;
    u32 compatibleGroupIds[6];
} EvaluationGroupCompatibilityRecord;

const EvaluationGroupCompatibilityRecord gClanPubEvaluationGroupCompatibilityRecords[2] = {
    { 52, 6, { 157, 158, 159, 160, 161, 162 } },
    { 24, 6, { 25, 26, 27, 28, 29, 30 } },
};
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);

#pragma opt_strength_reduction off
BOOL ClanPub_UnitMatchesEvaluationGroup(u32 unit, u32 evaluationGroupId)
{
    u32 unitEvaluationGroupId;
    u32 i;
    u32 z;
    u32 j;
    const EvaluationGroupCompatibilityRecord *compatibilityRecord;
    if (unit == 0) {
        return 0;
    }
    unitEvaluationGroupId = Unit_GetProperty(unit, 6);
    if (unitEvaluationGroupId == evaluationGroupId) {
        return 1;
    }
    i = z = 0;
    goto cond;
body:
    compatibilityRecord = &gClanPubEvaluationGroupCompatibilityRecords[i];
    if (evaluationGroupId == compatibilityRecord->evaluationGroupId) {
        j = z;
        goto c2;
b2:
        if (unitEvaluationGroupId == compatibilityRecord->compatibleGroupIds[j]) {
            return 1;
        }
        j++;
c2:
        if (j < compatibilityRecord->count) goto b2;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

#pragma opt_loop_invariants reset

const float gClanPubEvaluationGroupCompatibilityRecordsUnreferencedData[4] = { 1.3f, 0.9f, 0.6f, 0.0f };
