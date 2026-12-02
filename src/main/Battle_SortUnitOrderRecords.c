#include "types.h"

extern void MATH_QSort(s32 base, s32 elementCount, s32 elementSize, void *cmp, s32 workBuffer);
extern s32 Battle_CompareUnitOrderRecords(void *left, void *right);

void Battle_SortUnitOrderRecords(s32 orderRecords, s32 recordCount)
{
    MATH_QSort(orderRecords, recordCount, 0xc, Battle_CompareUnitOrderRecords, 0);
}
