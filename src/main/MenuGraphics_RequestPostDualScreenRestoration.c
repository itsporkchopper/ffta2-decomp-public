#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; u8 pad2[0x14]; s32 f2c; } gMenuGraphicsSubDisplayTransitionOffsetX;
void MenuGraphics_RequestPostDualScreenRestoration(void) {
    gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 9;
    gMenuGraphicsSubDisplayTransitionOffsetX.f2c = 0;
}
