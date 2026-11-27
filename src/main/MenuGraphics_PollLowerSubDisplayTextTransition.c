#include "types.h"
extern struct { u32 pad[5]; s32 f14; u32 pad2; s32 f1c; s32 f20; } gMenuGraphicsSubDisplayTransitionOffsetX;
s32 MenuGraphics_PollLowerSubDisplayTextTransition(void)
{
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f20 == 0) {
        return 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 4) {
        return 1;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.f20 = 0;
    return 2;
}
