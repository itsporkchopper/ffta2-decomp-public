#include "types.h"

extern s32 func_ov013_02136230(s32 a, s32 b);
extern u8 *func_ov013_021361bc(void);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_021360a0(s32 a, s32 b, s32 c);

s32 func_ov013_02136dc8(s32 a, s32 b)
{
    s32 r;
    u8 *p;

    r = func_ov013_02136230(1, 2);
    if (r != 0) {
        return r;
    }
    p = func_ov013_021361bc();
    *(u16 *)(p + 0x150) = 0;
    *(u32 *)(p + 0x14c) = 0;
    func_ov013_02136030(8, a);
    r = func_ov013_021360a0(8, 1, b);
    if (r == 0) {
        r = 2;
    }
    return r;
}
