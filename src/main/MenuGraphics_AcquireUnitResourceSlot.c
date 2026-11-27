#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { u32 f0; u32 f4; u8 pad[0x514 - 8]; u32 f514; u8 f518; u8 pad2[0x520 - 0x519]; } S;
typedef struct { u8 pad[0x4774]; u32 cnt; S s[3]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern S *MenuGraphics_FindOrEvictUnitResourceSlot();
extern void MI_CpuFill8(void *p, u32 v, u32 n);
S *MenuGraphics_AcquireUnitResourceSlot(u32 key)
{
    s32 i = 0;
    S *p;
    u32 w;
    goto cond;
body:
    w = gMenuGraphicsUnitResourceState->s[i].f4;
    if (w == key) {
        gMenuGraphicsUnitResourceState->s[i].f514 = 0;
        gMenuGraphicsUnitResourceState->s[i].f518 = 0;
        return &gMenuGraphicsUnitResourceState->s[i];
    }
    i++;
cond:
    if (i < 3) goto body;
    p = MenuGraphics_FindOrEvictUnitResourceSlot();
    MI_CpuFill8(p, 0, 0x520);
    p->f0 = 1;
    p->f4 = key;
    *(u32 *)((u8 *)p + 0x51c) = gMenuGraphicsUnitResourceState->cnt;
    gMenuGraphicsUnitResourceState->cnt++;
    return p;
}
