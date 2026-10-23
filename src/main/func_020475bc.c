#include "types.h"
extern s32 func_02011d18(s32 a);
s32 func_020475bc(s32 a, s32 b)
{
    if (func_02011d18(a) > func_02011d18(b)) {
        if (a < 0) return 1;
        return 2;
    }
    if (b < 0) return 3;
    return 0;
}
