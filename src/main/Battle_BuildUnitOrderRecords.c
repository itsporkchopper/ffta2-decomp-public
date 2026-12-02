#include "types.h"

#pragma opt_strength_reduction off

extern s32 *Battle_GetUnitTable(void);
extern s32 Array_HasS32Value(s32 value, s32 values, s32 valueCount);
extern s32 Battle_IsUnitOrderCandidate(s32 unit);
extern void Battle_InitializeUnitOrderRecord(void *orderRecord, s32 unit);

s32 Battle_BuildUnitOrderRecords(u8 *orderRecordsOut, s32 unused, s32 excludedUnits, s32 excludedUnitCount)
{
    s32 i, recordCount;
    i = recordCount = 0;
    goto cond;
body:
    if (Battle_GetUnitTable()[i] == 0) goto next;
    if (Array_HasS32Value(Battle_GetUnitTable()[i], excludedUnits, excludedUnitCount) != 0) goto next;
    if (Battle_IsUnitOrderCandidate(Battle_GetUnitTable()[i]) == 0) goto next;
    Battle_InitializeUnitOrderRecord(orderRecordsOut + recordCount * 12, Battle_GetUnitTable()[i]);
    recordCount++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return recordCount;
}
