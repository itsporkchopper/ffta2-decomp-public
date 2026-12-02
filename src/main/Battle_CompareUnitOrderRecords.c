#include "types.h"

typedef struct UnitOrderRecord {
    u32 id;
    s16 readiness;
    u8 b6, b7, b8, flag4Set, isCurrentUnit;
} UnitOrderRecord;

s32 Battle_CompareUnitOrderRecords(UnitOrderRecord *left, UnitOrderRecord *right)
{
    if (left == right) return 0;
    if (left->isCurrentUnit != 0) return -1;
    if (right->isCurrentUnit != 0) return 1;
    if (left->flag4Set != 0) {
        if (right->isCurrentUnit != 0) return 1;
        return -1;
    }
    if (right->flag4Set != 0) {
        if (left->isCurrentUnit != 0) return -1;
        return 1;
    }
    if (left->readiness > right->readiness) return -1;
    if (left->readiness < right->readiness) return 1;
    if (left->id < right->id) return -1;
    return 1;
}
