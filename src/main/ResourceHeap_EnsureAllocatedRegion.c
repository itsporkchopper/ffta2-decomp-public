#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 padx[3]; u32 f3c; u32 f40; } gResourceHeaps;
extern u8 gResourceHeapEntryPools[];
extern u8 gResourceHeapAllocatedRegionFreeList[];
typedef struct { u8 pad[8]; u32 f8; u32 fc; } Obj;
extern void *Mem_AllocSigned(s32, s32);
extern Obj *Pool_AllocEntryThunk(void *, s32, s32);
extern void DList_Append(void *, void *);
void ResourceHeap_EnsureAllocatedRegion(void)
{
    Obj *o;
    if (gResourceHeaps.f3c != 0) return;
    gResourceHeaps.f3c = (u32)Mem_AllocSigned(5, 0x23000);
    gResourceHeaps.f40 = 0x23000;
    o = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
    o->f8 = gResourceHeaps.f3c;
    o->fc = gResourceHeaps.f40;
    DList_Append(o, gResourceHeapAllocatedRegionFreeList);
}
