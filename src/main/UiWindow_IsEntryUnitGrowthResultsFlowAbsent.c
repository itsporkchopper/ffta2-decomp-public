#include "types.h"

extern struct { u32 pad[2]; u32 f8; } data_02131ce0;

BOOL UiWindow_IsEntryUnitGrowthResultsFlowAbsent(void)
{
    switch (data_02131ce0.f8) {
    default:
        return 0;
    case 0:
        return 1;
    }
}
