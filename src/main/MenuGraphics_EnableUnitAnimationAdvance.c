#include "menu_graphics_unit_resource.h"
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
void MenuGraphics_EnableUnitAnimationAdvance(void) {
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) return;
    gMenuGraphicsUnitResourceState->animationAdvanceEnabled = 1;
}
