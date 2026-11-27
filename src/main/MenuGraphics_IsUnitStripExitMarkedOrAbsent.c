#include "types.h"
typedef struct { u8 pad[0x2e0]; u32 key; u8 pad2[0x2f2 - 0x2e4]; u8 :2; u8 f2f2 : 1; u8 : 5; u8 pad3[1]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_IsUnitStripExitMarkedOrAbsent(u32 a) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        B *b = &gMenuGraphicsUnitResourceState->b[i];
        if (b->key == a) {
            return b->f2f2 == 1;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return 1;
}
