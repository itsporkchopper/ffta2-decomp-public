#include "types.h"
typedef struct { u32 pad[2]; u32 unitSummary; } UiWindowsView;
extern UiWindowsView gUiWindows;
u32 UiWindow_IsUnitSummaryAbsent(void)
{
    return gUiWindows.unitSummary == 0;
}
