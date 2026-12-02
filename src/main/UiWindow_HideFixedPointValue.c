#include "types.h"
typedef struct { u8 pad[0x7c]; u8 lifecyclePhase; } UiWindowView;
typedef struct { u32 pad[6]; UiWindowView *fixedPointValueWindow; UiWindowView *f1c; UiWindowView *f20; } UiWindowsSlotView;
extern UiWindowsSlotView gUiWindows;
extern void UiObj_HideTree(UiWindowView *);
void UiWindow_HideFixedPointValue(void)
{
    UiWindowView *window = gUiWindows.fixedPointValueWindow;
    u32 lifecyclePhase;
    if (window == 0) return;
    lifecyclePhase = window->lifecyclePhase;
    if (lifecyclePhase != 0) { if (lifecyclePhase != 5) { if (lifecyclePhase != 6) goto go; } } return; go:;
    UiObj_HideTree(window);
}
