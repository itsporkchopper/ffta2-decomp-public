#include "types.h"
typedef struct { u32 pad[2]; u32 unitSummaryWindow; } UiWindowsRegistryPrefixView;
extern UiWindowsRegistryPrefixView gUiWindows;
extern void UiWindow_HandleUnitSummaryMessage(void);
extern void UiObj_Create(u32, u32, void (*)(void), void *);
void UiWindow_CreateUnitSummary(u32 itemVisibilityMode, u32 unit)
{
    struct { u32 z; u32 a; u32 b; } initMessage;
    if (gUiWindows.unitSummaryWindow != 0) return;
    if (unit == 0) return;
    initMessage.a = itemVisibilityMode;
    initMessage.b = unit;
    UiObj_Create(0, 0x1d4, UiWindow_HandleUnitSummaryMessage, &initMessage);
}
