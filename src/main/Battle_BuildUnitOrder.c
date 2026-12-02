#include "types.h"

#pragma opt_lifetimes off

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 b6, b7, flag18Counter, b9, isCurrentUnit;
    u8 pad[1];
} UnitOrderRecord;

extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Battle_BuildUnitOrderRecords(UnitOrderRecord *out, s32 unused, s32 excludedUnits, s32 excludedUnitCount);
extern void Battle_AdvanceUnitOrderUntilReady(UnitOrderRecord *orderRecords, s32 recordCount, s32 storeReadiness);
extern void Battle_ConsumeUnitOrderReadiness(UnitOrderRecord *orderRecord, s32 readinessCost);
extern void Unit_SetFlagCounter(u32 id, s32 flagIndex, s32 counterValue);
extern void Battle_ClearUnitReadiness(u32 unit);

void Battle_BuildUnitOrder(s32 *orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits, s32 excludedUnits, s32 excludedUnitCount, s32 firstReadinessCost)
{
    UnitOrderRecord orderRecords[18];
    s32 recordCount, readinessCost, i, storeReadiness;

    MI_CpuFill8(orderRecords, 0, 0xd8);
    recordCount = Battle_BuildUnitOrderRecords(orderRecords, 1, excludedUnits, excludedUnitCount);
    if (recordCount == 0) {
        MI_CpuFill8(orderedUnitsOut, 0, outputCount * 4);
        return;
    }
    storeReadiness = applyToUnits;
    readinessCost = firstReadinessCost;
    i = 0;
    goto cond1;
body1:
    Battle_AdvanceUnitOrderUntilReady(orderRecords, recordCount, storeReadiness);
    Battle_ConsumeUnitOrderReadiness(orderRecords, readinessCost);
    readinessCost = 0x32;
    storeReadiness = 0;
    i++;
cond1:
    if (i < turnOffset) goto body1;
    i = 0;
    goto cond2;
body2:
    if (turnOffset < 0) {
        orderedUnitsOut[i] = 0;
        goto inci;
    }
    Battle_AdvanceUnitOrderUntilReady(orderRecords, recordCount, storeReadiness);
    Battle_ConsumeUnitOrderReadiness(orderRecords, readinessCost);
    storeReadiness = 0;
    if (orderRecords[0].flag18Counter != 0) {
        orderRecords[0].flag18Counter--;
        if (applyToUnits != 0) Unit_SetFlagCounter(orderRecords[0].id, 0x18, orderRecords[0].flag18Counter);
    }
    if (orderRecords[0].flag18Counter != 0) {
        orderRecords[0].readiness = 0;
        if (applyToUnits != 0) Battle_ClearUnitReadiness(orderRecords[0].id);
    } else {
        readinessCost = 0x32;
        orderedUnitsOut[i] = orderRecords[0].id;
inci:
        i++;
    }
    turnOffset++;
cond2:
    if (i < outputCount) goto body2;
}
