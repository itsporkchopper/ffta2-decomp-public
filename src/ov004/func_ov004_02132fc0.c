#include "types.h"
extern void Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
void func_ov004_02132fc0(s32 x) {
    if (x < 0) x = -x;
    Mem_AllocFromHeap(6, x, 4, 0);
}
