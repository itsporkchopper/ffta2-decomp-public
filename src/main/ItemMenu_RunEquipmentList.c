#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 listState; } gItemMenuControlStateStorage;
extern void *ResourceHeap_Alloc(s32 heapId, s32 sizeBytes);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ItemMenu_RunItemList(u32 task);
extern void ResourceHeap_Free(s32 heapId, void *address);
extern void ItemMenu_LoadListResources(u32 task, s32 b);
extern void ItemMenu_ReleaseListResources(u32 task, s32 b);

void ItemMenu_RunEquipmentList(u32 task)
{
    ItemMenu_LoadListResources(task, 1);
    gItemMenuControlStateStorage.listState = (u32)ResourceHeap_Alloc(4, 0xa30 - 4);
    MI_CpuFill8((void *)gItemMenuControlStateStorage.listState, 0, 0xa2c);
    ((u32 *)gItemMenuControlStateStorage.listState)[1] = 2;
    ItemMenu_RunItemList(task);
    ResourceHeap_Free(4, (void *)gItemMenuControlStateStorage.listState);
    gItemMenuControlStateStorage.listState = 0;
    ItemMenu_ReleaseListResources(task, 1);
}
