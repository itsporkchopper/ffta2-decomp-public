#include "types.h"

extern s32 MenuGraphics_GetSceneTaskIndex(void);
extern s32 ResourceHeap_Alloc(s32 heapId, s32 sizeBytes);
extern s32 Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
s32 gAllocMode = 1;
s32 gAllocCategoryHeapIds[3] = { 4, 6, 5 };
static inline s32 allocSignedFromHeap(s32 heapId, s32 signedSize)
{
    s32 fromFront;
    s32 size = signedSize;
    fromFront = signedSize < 0 ? 0 : (size = signedSize, 1);
    if (size < 0) size = -size;
    return Mem_AllocFromHeap(heapId, size, 7, fromFront);
}
s32 Mem_AllocByCategory(s32 signedSize, s32 category)
{
    s32 heapId = gAllocCategoryHeapIds[category];
    if (heapId == 4) {
        switch (gAllocMode) {
        case 1:
            if (MenuGraphics_GetSceneTaskIndex() == 3) return ResourceHeap_Alloc(1, signedSize);
            return ResourceHeap_Alloc(0, signedSize);
        case 2:
            return ResourceHeap_Alloc(1, signedSize);
        case 3:
            return allocSignedFromHeap(6, signedSize);
        case 4:
            return ResourceHeap_Alloc(2, signedSize);
        case 5:
            return ResourceHeap_Alloc(3, signedSize);
        case 6:
            return allocSignedFromHeap(5, signedSize);
        default:
            return 0;
        }
    } else {
        return allocSignedFromHeap(heapId, signedSize);
    }
}

extern s32 ResourceHeap_AllocTail(s32 heapId, s32 sizeBytes);
static inline s32 ab(s32 k, s32 n)
{
    s32 f;
    s32 m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    return Mem_AllocFromHeap(k, m, 7, f);
}
s32 Mem_AllocTailByCategory(s32 n, s32 i)
{
    s32 t = gAllocCategoryHeapIds[i];
    if (t == 4) {
        switch (gAllocMode) {
        case 1:
            if (MenuGraphics_GetSceneTaskIndex() == 3) return ResourceHeap_AllocTail(1, n);
            return ResourceHeap_AllocTail(0, n);
        case 2:
            return ResourceHeap_Alloc(1, n);
        case 3:
            return ab(6, n);
        case 4:
            return ResourceHeap_Alloc(2, n);
        case 5:
            return ResourceHeap_Alloc(3, n);
        case 6:
            return ab(5, n);
        default:
            return 0;
        }
    } else {
        if (n < 0) n = -n;
        return Mem_AllocFromHeap(t, n, 7, 0);
    }
}

extern s32 ResourceHeap_Free(s32 heapId, s32 address);
extern s32 Mem_Free(s32 ptr);
s32 Mem_FreeAny(s32 ptr)
{
    s32 freed;
    freed = ResourceHeap_Free(0, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(3, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(1, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(2, ptr);
    if (freed != 0) return freed;
    return Mem_Free(ptr);
}

void Mem_SetAllocMode(u32 allocMode) { gAllocMode = allocMode; }

void Mem_ResetAllocMode(void) { gAllocMode = 1; }
