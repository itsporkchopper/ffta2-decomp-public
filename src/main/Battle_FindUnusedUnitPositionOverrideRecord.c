#include "types.h"
typedef struct { u32 f0, f4; s32 useCount; u32 pad[4]; } TemporaryUnitPositionOverrideRecordView;
#pragma opt_strength_reduction off
TemporaryUnitPositionOverrideRecordView *Battle_FindUnusedUnitPositionOverrideRecord(TemporaryUnitPositionOverrideRecordView *overrideRecords)
{
    u32 i = 0;
    goto cond;
body:
    {
        TemporaryUnitPositionOverrideRecordView *overrideRecord = &overrideRecords[i];
        if (overrideRecord->useCount <= 0) return overrideRecord;
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
