#include "types.h"

#pragma opt_strength_reduction off

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 b6, b7, b8, b9, isCurrentUnit;
    u8 pad[1];
} UnitOrderRecord;

extern void Battle_SortUnitOrderRecords(UnitOrderRecord *orderRecords, s32 n);
extern s32 Battle_IsUnitOrderEntryReady(UnitOrderRecord *orderRecord);
extern void Battle_AdvanceUnitOrderReadiness(UnitOrderRecord *orderRecord, s32 writeUnitReadiness);

void Battle_AdvanceUnitOrderUntilReady(UnitOrderRecord *orderRecords, s32 recordCount, s32 writeUnitReadiness)
{
    s32 i, noOtherEntryReady, j;

    for (;;) {
        Battle_SortUnitOrderRecords(orderRecords, recordCount);
        if (Battle_IsUnitOrderEntryReady(orderRecords) != 0) {
            if (orderRecords->isCurrentUnit != 0) {
                orderRecords->isCurrentUnit = 0;
                return;
            }
            if (orderRecords->b9 != 0) orderRecords->b9 = 0;
            return;
        }
        noOtherEntryReady = 1;
        i = 1;
        goto c1;
b1:
        if (Battle_IsUnitOrderEntryReady(&orderRecords[i]) != 0) {
            noOtherEntryReady = 0;
            goto e1;
        }
        i++;
c1:
        if (i < recordCount) goto b1;
e1:
        if (noOtherEntryReady == 0) continue;
        j = 0;
        goto c2;
b2:
        Battle_AdvanceUnitOrderReadiness(&orderRecords[j], writeUnitReadiness);
        j++;
c2:
        if (j < recordCount) goto b2;
    }
}
