#include "types.h"
extern struct { u32 pad[4]; u16 *p; } gEventMessageSegmentedTextPanelExitRequested;
extern u16 *UiTexture_RequestFaceById(u32 a, u32 b);
void EventScript_EnsureChoiceFaceTexture(u32 a, u32 b)
{
    u16 *r;
    if (gEventMessageSegmentedTextPanelExitRequested.p != 0) return;
    r = UiTexture_RequestFaceById(a, 0);
    gEventMessageSegmentedTextPanelExitRequested.p = r;
    if (r != 0 && b != 0) r[6] |= 0x8000;
}
