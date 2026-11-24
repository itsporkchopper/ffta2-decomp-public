#include "types.h"
extern s32 data_ov011_02143dfc;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void *func_ov011_02143900(s32 size) {
    s32 n, sg, k;
    k = data_ov011_02143dfc;
    n = size; sg = size < 0 ? 0 : (n = size, 1);
    if (n < 0) n = -n;
    return Mem_AllocFromHeap(k, n, 4, sg);
}