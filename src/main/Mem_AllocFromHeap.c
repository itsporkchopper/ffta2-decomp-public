#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E *Mem_GetHeapEntry(u32 n);
extern u32 func_0201aefc(u32 a, s32 b, s32 c);

u32 Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d)
{
    s32 k = 0x20;
    E *e = Mem_GetHeapEntry(a);
    if (e == 0 || b <= 0) {
        return 0;
    }
    if (e->b == 0) {
        return 0;
    }
    if (d == 0) {
        k = -0x20;
    }
    return func_0201aefc(e->b, b, k);
}
