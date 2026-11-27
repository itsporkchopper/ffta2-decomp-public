#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
typedef struct { u32 f0; u32 f4; u8 pad[0x514 - 8]; u32 f514; u8 f518; u8 pad2[3]; u32 f51c; } S;
typedef struct { u8 pad[0x4774]; u32 cnt; S s[3]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern void MenuGraphics_ResetUnitResourceSlot(void *p);
S *MenuGraphics_FindOrEvictUnitResourceSlot(s32 unused, s32 best)
{
    s32 i;
    u32 mn;
    mn = 0xffffffff;
    i = 0;
    goto c1;
b1:
    if (gMenuGraphicsUnitResourceState->s[i].f0 == 0) return &gMenuGraphicsUnitResourceState->s[i];
    i++;
c1:
    if (i < 3) goto b1;
    i = 0;
    goto c2;
b2:
    if (gMenuGraphicsUnitResourceState->s[i].f51c < mn) {
        best = i;
        mn = gMenuGraphicsUnitResourceState->s[i].f51c;
    }
    i++;
c2:
    if (i < 3) goto b2;
    MenuGraphics_ResetUnitResourceSlot(&gMenuGraphicsUnitResourceState->s[best]);
    return &gMenuGraphicsUnitResourceState->s[best];
}
