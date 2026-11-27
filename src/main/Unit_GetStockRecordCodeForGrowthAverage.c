#include "types.h"
u32 Unit_GetStockRecordCodeForGrowthAverage(u32 a)
{
    if (a <= 10) return 0x6a;
    if (a <= 20) return 0x6b;
    if (a <= 30) return 0x6c;
    if (a <= 40) return 0x6d;
    if (a <= 50) return 0x6e;
    if (a <= 60) return 0x6f;
    if (a <= 70) return 0x70;
    if (a <= 80) return 0x71;
    if (a <= 90) return 0x72;
    return 0x73;
}
