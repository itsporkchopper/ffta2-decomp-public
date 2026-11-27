#include "types.h"
extern s32 MenuGraphics_GetSceneTaskIndex(void);
extern s32 ResourceHeap_Alloc(s32 a, s32 b);
extern s32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern s32 gAllocCategoryHeapIds[];
extern s32 gAllocMode;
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
