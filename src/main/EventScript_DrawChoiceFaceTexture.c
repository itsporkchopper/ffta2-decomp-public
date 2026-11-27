#include "types.h"
extern struct { u32 pad[4]; void *p; } gEventMessageSegmentedTextPanelExitRequested;
extern void UiTexture_DrawPairedRectList(void *p, u32 a, u32 b, u32 c, u32 d, u32 e);
void EventScript_DrawChoiceFaceTexture(u32 a, u32 b, u32 c)
{
    if (gEventMessageSegmentedTextPanelExitRequested.p == 0) return;
    UiTexture_DrawPairedRectList(gEventMessageSegmentedTextPanelExitRequested.p, a, b, c, 0, 0);
}
