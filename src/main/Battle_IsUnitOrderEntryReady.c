#include "types.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 b6, b7, b8, flag4Set, isCurrentUnit;
} UnitOrderRecord;

s32 Battle_IsUnitOrderEntryReady(UnitOrderRecord *orderRecord)
{
    if (orderRecord->isCurrentUnit != 0) return 1;
    if (orderRecord->flag4Set != 0) return 1;
    return orderRecord->readiness >= 100;
}
