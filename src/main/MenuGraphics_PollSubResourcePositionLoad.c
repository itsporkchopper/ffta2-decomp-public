#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
typedef struct { void *f0; u32 *f4; } GG;
extern GG gMenuGraphicsSubResourcePositionLoadState;
extern u8 gMenuGraphicsUnitStripPropertyIconLayout[];
extern s32 FileEntry_IsDone(void *);
extern void MI_CpuCopy8(u32, void *, u32);
extern void MenuGraphics_ClearSubResourcePositionLoad(void);
s32 MenuGraphics_PollSubResourcePositionLoad(void)
{
    u32 h[4];
    s32 i;
    GG *g = &gMenuGraphicsSubResourcePositionLoadState;
    if (g->f0 == 0 || g->f4 == 0) return 1;
    if (FileEntry_IsDone(g->f0) != 0) {
        i = 0;
        goto cond;
body:
        h[i] = gMenuGraphicsSubResourcePositionLoadState.f4[i];
        i++;
cond:
        if (i < 4) goto body;
        { u32 t = h[2] + (h[0] + h[1]) + 0x10; MI_CpuCopy8((u32)gMenuGraphicsSubResourcePositionLoadState.f4 + t, gMenuGraphicsUnitStripPropertyIconLayout, h[3]); }
        MenuGraphics_ClearSubResourcePositionLoad();
        return 1;
    }
    return 0;
}
