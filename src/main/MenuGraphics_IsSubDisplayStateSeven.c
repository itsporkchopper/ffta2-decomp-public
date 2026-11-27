#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
s32 MenuGraphics_IsSubDisplayStateSeven(void) {
    return gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 7;
}
