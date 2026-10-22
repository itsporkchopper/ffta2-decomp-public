#include "types.h"

extern u8 *func_020cb02c(s32);

s32 func_ov011_02137674(s32 *a, s32 *b) {
    u8 *x = func_020cb02c(*a);
    u8 *y = func_020cb02c(*b);
    s32 d = x[10] - y[10];
    if (d == 0) {
        d = *a - *b;
    }
    return d;
}
