#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 f8; } data_02132410;
extern void *ResourceHeap_Alloc(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ItemMenu_RunItemList(u32 a);
extern void ResourceHeap_Free(s32 a, void *p);

void ItemMenu_RunSellList(u32 a)
{
    data_02132410.f8 = (u32)ResourceHeap_Alloc(4, 0xa30 - 4);
    MI_CpuFill8((void *)data_02132410.f8, 0, 0xa2c);
    ((u32 *)data_02132410.f8)[1] = 1;
    ItemMenu_RunItemList(a);
    ResourceHeap_Free(4, (void *)data_02132410.f8);
    data_02132410.f8 = 0;
}
