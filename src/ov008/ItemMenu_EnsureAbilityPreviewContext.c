#include "types.h"

extern void *data_ov008_02139d10;
extern void *Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void ItemMenu_EnsureAbilityPreviewContext(void)
{
    void *p;
    if (data_ov008_02139d10 != 0) {
        return;
    }
    p = Mem_AllocFromHeap(5, 0x18, 2, 1);
    data_ov008_02139d10 = p;
    MI_CpuFill8(p, 0, 0x18);
}
