#include "types.h"

extern s32 func_02011d18(s32);

s32 func_0205c594(s8 *a, s8 *b)
{
    s16 x = func_02011d18(a[0]) + func_02011d18(a[1]) - 3;
    s16 y = func_02011d18(b[0]) + func_02011d18(b[1]) - 3;
    if (x == y) {
        return 0;
    }
    if (x < 0) {
        if (y < 0) {
            if (func_02011d18(x) > func_02011d18(y)) {
                return 1;
            }
            return -1;
        }
        return 1;
    }
    if (y < 0) {
        return -1;
    }
    if (x < y) {
        return -1;
    }
    return 1;
}
