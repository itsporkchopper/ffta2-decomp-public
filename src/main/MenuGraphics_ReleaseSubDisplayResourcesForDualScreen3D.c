#include "types.h"
extern struct { u8 pad[0x14]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_ResetStatusTextCache(s32);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSharedSubResources(void);
void MenuGraphics_ReleaseSubDisplayResourcesForDualScreen3D(void) {
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 8;
    MenuGraphics_ResetStatusTextCache(0);
    MenuGraphics_ClearStatusTextObject();
    SubOam_ClearRange(0, -1);
    MenuGraphics_QueueSubOam();
    MenuGraphics_ReleaseSharedSubResources();
}
