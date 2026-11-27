#include "types.h"
typedef struct { u8 pad[0x2e0]; u32 key; u32 f2e4; u8 pad2[0x2f4 - 0x2e8]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern s32 MenuGraphics_PollCachedUnitResourceLoads(void);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollUnitResourceReadsComplete(void) {
    s32 i;
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return 0;
    i = 0;
    goto cond;
body:
    {
        B *b = &gMenuGraphicsUnitResourceState->b[i];
        if (b->key != 0 && b->f2e4 != 0) return 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return 1;
}
