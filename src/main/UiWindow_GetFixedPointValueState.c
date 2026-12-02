#include "types.h"
typedef struct { u8 pad[0x7c]; u8 lifecyclePhase; } UiFixedPointValueWindowPrefixView;
typedef struct { u32 pad[6]; UiFixedPointValueWindowPrefixView *fixedPointValueWindow; UiFixedPointValueWindowPrefixView *f1c; UiFixedPointValueWindowPrefixView *f20; } UiWindowsRegistryPrefixView;
extern UiWindowsRegistryPrefixView gUiWindows;
u32 UiWindow_GetFixedPointValueState(void)
{
    UiFixedPointValueWindowPrefixView *fixedPointValueWindow = gUiWindows.fixedPointValueWindow;
    if (fixedPointValueWindow != 0) return fixedPointValueWindow->lifecyclePhase;
    return 0;
}
