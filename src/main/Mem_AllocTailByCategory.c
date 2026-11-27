#include "types.h"
extern s32 MenuGraphics_GetSceneTaskIndex(void);
extern s32 ResourceHeap_Alloc(s32 a, s32 b);
extern s32 ResourceHeap_AllocTail(s32 a, s32 b);
extern s32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern s32 gAllocCategoryHeapIds[];
extern s32 gAllocMode;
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
