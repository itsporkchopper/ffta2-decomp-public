#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern E gHeaps[];
extern u8 gHeapEntryPools[];
extern u8 gGraphicsHeapDescriptors2Through10[];
extern u8 gGraphicsSharedTextureHeapRange[];
extern u8 gGraphicsHeapDescriptors11Through14[];
extern u8 gGraphicsSharedTextureHeapListsAndId[];
extern void Heap_ResetFreeRegions(void *, void *, u32);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
extern void GraphicsHeap_ResetById(u32);
void GraphicsHeap_ConfigureDualScreenEffectLayout(void) {
    R *r;
    Heap_ResetFreeRegions(gGraphicsHeapDescriptors2Through10, gHeapEntryPools, 4);
    Heap_ResetFreeRegions(gGraphicsSharedTextureHeapRange, gHeapEntryPools, 4);
    Heap_ResetFreeRegions(gGraphicsHeapDescriptors11Through14, gHeapEntryPools, 3);
    GraphicsHeap_ResetById(1);
    gHeaps[1].a = 0x18000;
    gHeaps[1].b = 0x28000;
    r = Pool_AllocEntryThunk(gHeapEntryPools, 4, 0x14);
    r->f8 = gHeaps[1].a;
    r->fc = gHeaps[1].b;
    DList_Append(r, gGraphicsSharedTextureHeapListsAndId);
    gHeaps[1].e = 1;
}
