#include "types.h"

extern void MATH_QSort(s32 a, s32 b, s32 c, void *cmp, s32 e);
extern s32 Battle_CompareUnitOrderRecords(void *a, void *b);

void Battle_SortUnitOrderRecords(s32 a, s32 b)
{
    MATH_QSort(a, b, 0xc, Battle_CompareUnitOrderRecords, 0);
}
