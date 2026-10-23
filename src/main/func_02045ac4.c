#include "types.h"
extern s32 func_02011d18(s32 v);
s32 func_02045ac4(s8 *a, s8 *b) {
    s32 d1 = func_02011d18(a[0]) + func_02011d18(a[1]);
    s32 d2 = func_02011d18(b[0]) + func_02011d18(b[1]);
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return 0;
}
