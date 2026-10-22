#include "types.h"

extern s32 data_ov011_02143dfc;
extern void *func_0201f134(s32, s32, s32, s32);

void *func_ov011_02143900(s32 size) {
    s32 n = size;
    s32 sg;
    if (n < 0) sg = 0;
    if (n >= 0) sg = 1;
    if (n < 0) n = -n;
    return func_0201f134(data_ov011_02143dfc, n, 4, sg);
}
