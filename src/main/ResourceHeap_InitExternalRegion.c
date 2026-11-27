#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 f3c; u32 f40; } gResourceHeaps;
extern u8 gResourceHeapEntryPools[];
extern u8 gResourceHeapExternalRegionFreeList[];
extern u8 gResourceHeapExternalRegionUsedList[];
extern u8 gResourceHeapAllocatedRegionFreeList[];
extern u8 gResourceHeapAllocatedRegionUsedListAndId[];
typedef struct { u8 pad[8]; u32 f8; u32 fc; } Obj;
extern Obj *Pool_AllocEntryThunk(void *, s32, s32);
extern void DList_Append(void *, void *);
void ResourceHeap_InitExternalRegion(u32 a)
{
    Obj *o;
    gResourceHeaps.f28 = a;
    gResourceHeaps.f2c = 0x8000;
    o = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
    o->f8 = gResourceHeaps.f28;
    o->fc = gResourceHeaps.f2c;
    DList_Append(o, gResourceHeapExternalRegionFreeList);
}
