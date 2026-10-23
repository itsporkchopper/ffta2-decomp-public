#include "types.h"
extern s32 data_ov011_02143dfc;
extern void *func_0201f134(s32, s32, s32, s32);
void *func_ov011_02143900(s32 size) {
    s32 n, sg, k;
    k = data_ov011_02143dfc;
    n = size; sg = size < 0 ? 0 : (n = size, 1);
    if (n < 0) n = -n;
    return func_0201f134(k, n, 4, sg);
}