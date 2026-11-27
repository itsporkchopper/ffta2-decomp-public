#include "types.h"
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u32 w; u8 pad[0x2c]; } gMenuGraphicsFirstQueuedUnitStripShiftActive[];
extern struct { u32 w; u8 pad[0x2c]; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[];
typedef struct { u8 b; u8 pad[0x2f]; } B8;
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 MenuGraphics_ClearUnitStripScrollRequests(u32 *out) {
    u8 i;
    s32 r = 0;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    i = 0;
    goto c1;
b1:
    if (*(u8 *)&gMenuGraphicsFirstQueuedUnitStripShiftActive[i].w == 1) r = 1;
    *(u8 *)&gMenuGraphicsFirstQueuedUnitStripShiftActive[i].w = 0;
    i++;
c1:
    if (i < 0x18) goto b1;
    if (out != 0) {
        i = 0;
        goto c2;
    b2:
        out[i] = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[i].w;
        i++;
    c2:
        if (i < 9) goto b2;
    }
    return r;
}

