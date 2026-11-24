#include "types.h"
extern void ItemInfo_RequestDetailView(s32);
extern s32 gItemInfoStatComparison[];
extern s16 gItemInfoState[];
void ItemInfo_ShowItemComparison(s32 itemId)
{
    s32 comparisonMode;
    ItemInfo_RequestDetailView(2);
    comparisonMode = gItemInfoStatComparison[0];
    gItemInfoState[2] = itemId;
    if (comparisonMode == 0) gItemInfoStatComparison[0] = 2;
}
