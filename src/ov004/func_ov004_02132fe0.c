#include "types.h"
extern void Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
void func_ov004_02132fe0(s32 x) {
    s32 m, f;
    m = x; f = x < 0 ? 0 : (m = x, 1); if (m < 0) m = -m;
    Mem_AllocFromHeap(5, m, 4, f);
}
