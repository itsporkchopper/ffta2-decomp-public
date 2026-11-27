#include "types.h"
extern struct { u32 pad[4]; void *p; } gEventMessageSegmentedTextPanelExitRequested;
extern void UiTexture_ReleaseIfPresent(void *p);
void EventScript_ReleaseChoiceFaceTexture(void)
{
    if (gEventMessageSegmentedTextPanelExitRequested.p == 0) return;
    UiTexture_ReleaseIfPresent(gEventMessageSegmentedTextPanelExitRequested.p);
    gEventMessageSegmentedTextPanelExitRequested.p = 0;
}
