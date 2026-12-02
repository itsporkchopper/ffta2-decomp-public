#include "types.h"
typedef struct { u8 pad[0x7c]; u8 lifecyclePhase; } UiWindowView;
typedef struct { u32 pad[6]; UiWindowView *f18; UiWindowView *f1c; UiWindowView *percentAndValueWindow; } UiWindowsSlotView;
extern UiWindowsSlotView gUiWindows;
extern void UiObj_HideTree(UiWindowView *);
void UiWindow_HidePercentAndValue(void)
{
    UiWindowView *window = gUiWindows.percentAndValueWindow;
    u32 lifecyclePhase;
    if (window == 0) return;
    lifecyclePhase = window->lifecyclePhase;
    if (lifecyclePhase != 0) { if (lifecyclePhase != 5) { if (lifecyclePhase != 6) goto go; } } return; go:;
    UiObj_HideTree(window);
}
