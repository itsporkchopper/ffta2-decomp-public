#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u8 pad[0x2e0]; u32 key; u8 pad2[0x2f2 - 0x2e4]; u8 :2; u8 f2f2 : 1; u8 : 5; u8 pad3[1]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern struct { u8 pad[0x14]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
void MenuGraphics_ClearUnitStripExitMarksForUnits(u32 *list, s32 n) {
    s32 j;
    s32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6 || gMenuGraphicsUnitResourceState == 0) return;
    i = 0;
    goto cond;
body:
    {
        u32 k = list[i];
        j = 0;
        goto cond2;
    body2:
        {
            B *b = &gMenuGraphicsUnitResourceState->b[j];
            if (b->key == k) {
                b->f2f2 = 0;
                goto next;
            }
        }
        j++;
    cond2:
        if (j < 0x18) goto body2;
    }
next:
    i++;
cond:
    if (i < n) goto body;
}
