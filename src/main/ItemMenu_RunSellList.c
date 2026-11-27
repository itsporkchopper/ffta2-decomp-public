#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 listState; } gItemMenuControlStateStorage;
extern void *ResourceHeap_Alloc(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ItemMenu_RunItemList(u32 a);
extern void ResourceHeap_Free(s32 a, void *p);

void ItemMenu_RunSellList(u32 task)
{
    gItemMenuControlStateStorage.listState = (u32)ResourceHeap_Alloc(4, 0xa30 - 4);
    MI_CpuFill8((void *)gItemMenuControlStateStorage.listState, 0, 0xa2c);
    ((u32 *)gItemMenuControlStateStorage.listState)[1] = 1;
    ItemMenu_RunItemList(task);
    ResourceHeap_Free(4, (void *)gItemMenuControlStateStorage.listState);
    gItemMenuControlStateStorage.listState = 0;
}
