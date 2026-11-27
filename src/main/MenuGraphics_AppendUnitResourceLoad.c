#include "types.h"
typedef struct { u8 pad[0x2e0]; s32 f2e0; s32 f2e4; s32 f2e8; s32 f2ec; u8 pad2[0x2f4 - 0x2f0]; } E;
typedef struct { u8 e[0x90]; E b[0x18]; } G;
extern struct { u8 pad[0xc]; s32 fc; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern G *gMenuGraphicsUnitResourceState;
extern s32 MenuGraphics_BeginUnitResourceRead(s32, void *, void *, s32);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_AppendUnitResourceLoad(s32 a) {
    u32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    {
        E *p = &gMenuGraphicsUnitResourceState->b[i];
        if (p->f2e0 == 0) {
            p->f2e0 = a;
            p->f2ec = MenuGraphics_BeginUnitResourceRead(a, &p->f2e4, &p->f2e8, 0);
            p->f2e0 = a;
            goto done;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
done:
    if (i == 0x18) {
        return 0;
    }
    return 1;
}
