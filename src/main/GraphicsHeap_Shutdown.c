#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
typedef struct { u32 pad[2]; u32 f8, fc; } N;
extern E gHeaps[];
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];
extern N *data_0212f048[2];
extern void DList_FreeAllToPool(void *, void *);
extern void Mem_FreeThunk(void *);
extern void GraphicsHeap_FreeEntryPools(void);
extern void MI_CpuFill8(void *, u32, u32);
void GraphicsHeap_Shutdown(void) {
    u8 i = 0;
    goto c1;
b1:
    DList_FreeAllToPool(&gHeaps[i].c, gHeapEntryPools);
    DList_FreeAllToPool(&gHeaps[i].d, gHeapEntryPools);
    MI_CpuFill8(&gHeaps[i], 0, 0x14);
    i++;
c1:
    if (i < 0xf) goto b1;
    i = 0;
    goto c2;
b2:
    DList_FreeAllToPool(&gSubBgCharacterHeaps[i].c, gHeapEntryPools);
    DList_FreeAllToPool(&gSubBgCharacterHeaps[i].d, gHeapEntryPools);
    i++;
c2:
    if (i < 4) goto b2;
    if (data_0212f048[0] != 0) {
        DList_FreeAllToPool(&data_0212f048[0]->f8, gHeapEntryPools);
        DList_FreeAllToPool(&data_0212f048[0]->fc, gHeapEntryPools);
        Mem_FreeThunk(data_0212f048[0]);
        data_0212f048[0] = 0;
    }
    if (data_0212f048[1] != 0) {
        DList_FreeAllToPool(&data_0212f048[1]->f8, gHeapEntryPools);
        DList_FreeAllToPool(&data_0212f048[1]->fc, gHeapEntryPools);
        Mem_FreeThunk(data_0212f048[1]);
        data_0212f048[1] = 0;
    }
    GraphicsHeap_FreeEntryPools();
}
