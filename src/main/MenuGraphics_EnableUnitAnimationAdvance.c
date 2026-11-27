#include "types.h"
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x56d8]; u32 f56d8; } *data_0213050c;
void MenuGraphics_EnableUnitAnimationAdvance(void) {
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) return;
    data_0213050c->f56d8 = 1;
}
