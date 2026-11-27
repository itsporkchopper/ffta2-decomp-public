#include "types.h"

extern void *gItemMenuAbilityPreviewContext;
extern void *Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void ItemMenu_EnsureAbilityPreviewContext(void)
{
    void *p;
    if (gItemMenuAbilityPreviewContext != 0) {
        return;
    }
    p = Mem_AllocFromHeap(5, 0x18, 2, 1);
    gItemMenuAbilityPreviewContext = p;
    MI_CpuFill8(p, 0, 0x18);
}
