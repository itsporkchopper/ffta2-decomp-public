#include "types.h"
typedef struct { u8 pad[0x378 + 0x4400 - 0x378]; } Pre;
typedef struct { u32 f0; u8 pad[0x510 - 4]; u32 f510; u8 pad2[0x520 - 0x514]; } S;
extern struct { u8 pad[0x4774]; u32 cnt; S s[3]; } *gMenuGraphicsUnitResourceState;
extern struct { u8 pad[0x14]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x1b0]; s32 f1b0; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 *MenuGraphics_FindUnitResourceSlot(u32);
extern s32 MenuGraphics_PollUnitResourceRead(void *, s32, s32, u32);
extern void Mem_FreeThunk(u32);
extern void MI_CpuFill8(void *, s32, s32);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_PollUnitResourceSlotCleanup(u32 a) {
    u32 *q;
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return 0;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 10) return 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) return 0;
    q = MenuGraphics_FindUnitResourceSlot(a);
    if (q != 0) {
        if (*q != 2 && *q != 1) goto cont;
        return 0;
    }
cont:
    i = 0;
    goto cond;
body:
    {
        S *s = &gMenuGraphicsUnitResourceState->s[i];
        if (s->f0 != 2 && s->f0 != 1) goto skip;
        {
            if (s->f510 != 0) {
                if (MenuGraphics_PollUnitResourceRead((u8 *)s + 0x508, 0, 0, s->f510) != 0) {
                    Mem_FreeThunk(s->f510);
                    s->f510 = 0;
                }
                MI_CpuFill8(s, 0, 0x520);
                return 0;
            }
        }
    }
skip:
    i++;
cond:
    if (i < 3) goto body;
    return 1;
}
