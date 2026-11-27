#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 baseAddress, sizeBytes, freeRegions, allocatedRegions, heapId; } E;
typedef struct { u32 pad[2]; u32 freeRegions, allocatedRegions; } N;
extern E gHeaps[];
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];
extern N *gGraphicsHeapRuntimeState[2];
extern void DList_FreeAllToPool(void *, void *);
extern void Mem_FreeThunk(void *);
extern void GraphicsHeap_FreeEntryPools(void);
extern void MI_CpuFill8(void *, u32, u32);
void GraphicsHeap_Shutdown(void) {
    u8 i = 0;
    goto c1;
b1:
    DList_FreeAllToPool(&gHeaps[i].freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&gHeaps[i].allocatedRegions, gHeapEntryPools);
    MI_CpuFill8(&gHeaps[i], 0, 0x14);
    i++;
c1:
    if (i < 0xf) goto b1;
    i = 0;
    goto c2;
b2:
    DList_FreeAllToPool(&gSubBgCharacterHeaps[i].freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&gSubBgCharacterHeaps[i].allocatedRegions, gHeapEntryPools);
    i++;
c2:
    if (i < 4) goto b2;
    if (gGraphicsHeapRuntimeState[0] != 0) {
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0]->freeRegions, gHeapEntryPools);
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0]->allocatedRegions, gHeapEntryPools);
        Mem_FreeThunk(gGraphicsHeapRuntimeState[0]);
        gGraphicsHeapRuntimeState[0] = 0;
    }
    if (gGraphicsHeapRuntimeState[1] != 0) {
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[1]->freeRegions, gHeapEntryPools);
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[1]->allocatedRegions, gHeapEntryPools);
        Mem_FreeThunk(gGraphicsHeapRuntimeState[1]);
        gGraphicsHeapRuntimeState[1] = 0;
    }
    GraphicsHeap_FreeEntryPools();
}
