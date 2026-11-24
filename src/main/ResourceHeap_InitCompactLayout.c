#include "types.h"
typedef struct { u32 baseAddress; u32 f4; } P;
typedef struct { u32 f0; u32 f4; u32 startAddress; u32 sizeBytes; u32 f10; } E;
extern P gResourceHeapArena;
extern P gResourceHeaps;
extern char gResourceHeapEntryPools[];
extern char gResourceHeapFreeLists[];
extern s32 Mem_AllocSigned(s32 a, u32 b);
extern void ResourceHeap_InitEntryPool(s32 a);
extern void ResourceHeap_ResetById(s32 a);
extern u32 ResourceHeap_AllocArenaTail(u32 a);
extern E *Pool_AllocEntryThunk(void *a, s32 b, s32 c);
extern void DList_Append(void *a, void *b);
extern void RenderScratch_Init(void);
void ResourceHeap_InitCompactLayout(void)
{
    u8 i;
    E *freeRegion;
    gResourceHeapArena.f4 = 0x10a00;
    gResourceHeapArena.baseAddress = Mem_AllocSigned(4, 0x10a00);
    ResourceHeap_InitEntryPool(0x80);
    i = 0;
    goto cond;
body:
    if (i != 4) ResourceHeap_ResetById(i);
    i++;
cond:
    if (i < 5) goto body;
    gResourceHeaps.baseAddress = ResourceHeap_AllocArenaTail(0x10000);
    gResourceHeaps.f4 = 0x10000;
    freeRegion = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gResourceHeaps.baseAddress;
    freeRegion->sizeBytes = gResourceHeaps.f4;
    DList_Append(freeRegion, gResourceHeapFreeLists);
    RenderScratch_Init();
}
