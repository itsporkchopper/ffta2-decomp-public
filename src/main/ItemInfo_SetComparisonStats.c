#include "types.h"

typedef struct { u16 firstValue, secondValue; } Pt;
extern u32 gItemInfoStatComparison;
extern Pt gItemInfoComparisonStats[4];
extern void ItemInfo_RequestRefresh();

void ItemInfo_SetComparisonStats(Pt *stats)
{
    u32 pairCount;
    Pt *comparisonStats;
    ItemInfo_RequestRefresh();
    gItemInfoStatComparison = 3;
    comparisonStats = gItemInfoComparisonStats;
    pairCount = 4;
    do {
        u32 firstValue = stats->firstValue;
        u32 secondValue = stats->secondValue;
        stats++;
        pairCount--;
        comparisonStats->firstValue = firstValue;
        comparisonStats->secondValue = secondValue;
        comparisonStats++;
    } while (pairCount != 0);
}
