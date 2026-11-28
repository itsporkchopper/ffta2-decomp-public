#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off
typedef struct { u32 baseAddress; u32 remainingBytes; } ResourceHeapArenaAccess;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern ResourceHeapArenaAccess gResourceHeapArena;
extern E gResourceHeaps[];
extern E gResourceHeapSizes[];
extern u32 gResourceHeapEntryPools[];
extern char gResourceHeap4BaseAndSize[];
extern char gResourceHeap4FreeList[];
extern u32 gResourceHeap4InitializationPending;
extern s32 Mem_AllocSigned(s32 a, u32 b);
extern void ResourceHeap_InitEntryPool(s32 a);
extern void ResourceHeap_ResetById(s32 a);
extern u32 ResourceHeap_AllocArenaTail(u32 a);
extern u32 Mem_AllocAbsoluteSizeFromHeapTail(s32 a, u32 b);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void Heap_ResetDescriptor(void *a, void *b);
extern E *Pool_AllocEntryThunk(void *a, s32 b, s32 c);
extern void DList_Append(void *a, void *b);
extern void RenderScratch_Init(void);
void ResourceHeap_InitDefaultLayout(void)
{
    u8 i;
    E *freeRegion;
    gResourceHeapArena.remainingBytes = 0x29ee0;
    gResourceHeapArena.baseAddress = Mem_AllocSigned(4, 0x29ee0);
    ResourceHeap_InitEntryPool(0x258);
    if (gResourceHeap4InitializationPending != 0) {
        s16 entryCount = 0x80;
        u32 alignedPoolBytes = (entryCount * 0x14 + 0x1f) & ~0x1f;
        gResourceHeapEntryPools[0x14] = entryCount;
        gResourceHeapEntryPools[3] = Mem_AllocAbsoluteSizeFromHeapTail(3, alignedPoolBytes);
        MI_CpuFill8(gResourceHeapEntryPools[3], 0, alignedPoolBytes);
    }
    i = 0;
    goto cond1;
body1:
    if (i != 4) ResourceHeap_ResetById(i);
    i++;
cond1:
    if (i < 5) goto body1;
    gResourceHeaps[0].f0 = ResourceHeap_AllocArenaTail(0x18800);
    gResourceHeaps[0].f4 = 0x18800;
    gResourceHeaps[1].f0 = ResourceHeap_AllocArenaTail(0xe800);
    gResourceHeaps[1].f4 = 0xe800;
    if (gResourceHeap4InitializationPending != 0) {
        Heap_ResetDescriptor(gResourceHeap4BaseAndSize, gResourceHeapEntryPools);
        gResourceHeaps[4].f10 = 4;
        gResourceHeaps[4].f0 = Mem_AllocAbsoluteSizeFromHeapTail(3, 0xb400);
        gResourceHeaps[4].f4 = 0xb400;
        freeRegion = Pool_AllocEntryThunk(gResourceHeapEntryPools, 3, 0x14);
        freeRegion->f8 = gResourceHeaps[4].f0;
        freeRegion->fc = gResourceHeaps[4].f4;
        DList_Append(freeRegion, gResourceHeap4FreeList);
        gResourceHeap4InitializationPending = 0;
    }
    i = 0;
    goto cond2;
body2:
    if (i != 2) {
        if (i != 3) {
            if (i != 4) {
                freeRegion = Pool_AllocEntryThunk(gResourceHeapEntryPools, 4, 0x14);
                freeRegion->f8 = gResourceHeaps[i].f0;
                freeRegion->fc = gResourceHeapSizes[i].f0;
                DList_Append(freeRegion, &gResourceHeaps[i].f8);
            }
        }
    }
    i++;
cond2:
    if (i < 5) goto body2;
    RenderScratch_Init();
}
