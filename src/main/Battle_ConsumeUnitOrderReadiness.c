#include "types.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 b6, b7, b8, flag4Set, isCurrentUnit;
} UnitOrderRecord;

extern s32 Unit_GetProperty(u32 unit, s32 propertyId);

static inline s32 chk(u32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

void Battle_ConsumeUnitOrderReadiness(UnitOrderRecord *orderRecord, s32 readinessCost)
{
    s32 remainingReadiness;
    if (orderRecord->isCurrentUnit != 0) {
        orderRecord->isCurrentUnit = 0;
    } else if (orderRecord->flag4Set != 0) {
        orderRecord->flag4Set = 0;
    }
    if (chk(orderRecord->id)) remainingReadiness = orderRecord->readiness - 100;
    else remainingReadiness = orderRecord->readiness - readinessCost;
    if (remainingReadiness < 0) remainingReadiness = 0;
    orderRecord->readiness = remainingReadiness;
}
