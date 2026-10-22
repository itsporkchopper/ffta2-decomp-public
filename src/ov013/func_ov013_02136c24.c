#include "types.h"

extern s32 func_ov013_021361e8(void);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_021360a0(s32 a, s32 b);

s32 func_ov013_02136c24(s32 a)
{
    s32 r;

    r = func_ov013_021361e8();
    if (r != 0) {
        return r;
    }
    func_ov013_02136030(1, a);
    r = func_ov013_021360a0(1, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}
