#include "types.h"
extern struct { u16 *p; s32 a; s32 b; } gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 Map_IsInitializationPending(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Map_ResetViewAndRenderState(void);
void Map_InitContext(void)
{
    void *m;
    if (Map_IsInitialized() != 0) return;
    if (Map_IsInitializationPending() != 0) return;
    m = Mem_AllocFromHeap(6, 0x1e8, 5, 1);
    MI_CpuFill8(m, 0, 0x1e8);
    gMapControl.p = m;
    Map_ResetViewAndRenderState();
    if (gMapControl.a != 0) *gMapControl.p = 2;
}
