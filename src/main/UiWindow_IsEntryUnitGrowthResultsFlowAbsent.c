#include "types.h"

extern struct { u32 pad[2]; u32 f8; } gUiWindowEntryUnitGrowthResultsFlowMode;

BOOL UiWindow_IsEntryUnitGrowthResultsFlowAbsent(void)
{
    switch (gUiWindowEntryUnitGrowthResultsFlowMode.f8) {
    default:
        return 0;
    case 0:
        return 1;
    }
}
