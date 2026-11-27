#include "types.h"

extern u8 gUiWindowEntryUnitGrowthResultsFlowMode;

void UiWindow_SetEntryUnitGrowthResultsFlowMode(s32 a, s32 b)
{
    u8 v;
    if (b != 0) {
        v = 2;
    } else {
        v = 4;
    }
    gUiWindowEntryUnitGrowthResultsFlowMode = v;
}
