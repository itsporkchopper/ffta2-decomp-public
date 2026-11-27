#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 listState; } data_02132410;
extern void *ResourceHeap_Alloc(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ItemMenu_RunItemList(u32 a);
extern void ResourceHeap_Free(s32 a, void *p);
extern void ItemMenu_LoadListResources(u32 a, s32 b);
extern void ItemMenu_ReleaseListResources(u32 a, s32 b);

void ItemMenu_RunEquipmentList(u32 task)
{
    ItemMenu_LoadListResources(task, 1);
    data_02132410.listState = (u32)ResourceHeap_Alloc(4, 0xa30 - 4);
    MI_CpuFill8((void *)data_02132410.listState, 0, 0xa2c);
    ((u32 *)data_02132410.listState)[1] = 2;
    ItemMenu_RunItemList(task);
    ResourceHeap_Free(4, (void *)data_02132410.listState);
    data_02132410.listState = 0;
    ItemMenu_ReleaseListResources(task, 1);
}
