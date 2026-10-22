#include "types.h"

extern s32 func_ov013_02136230(s32 a, s32 b);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_021360a0(s32 a, s32 b);

s32 func_ov013_02136c5c(s32 a)
{
    s32 r;

    r = func_ov013_02136230(1, 2);
    if (r != 0) {
        return r;
    }
    func_ov013_02136030(2, a);
    r = func_ov013_021360a0(2, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}
