#include "types.h"

typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *func_ov013_021361bc(void);
extern s32 func_ov013_02136230(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void func_ov013_02136030(s32 a, s32 b);
extern s32 func_ov013_021360a0(s32 a, s32 b);

s32 func_ov013_02137468(s32 a)
{
    S *s;
    s32 r;

    s = func_ov013_021361bc();
    r = func_ov013_02136230(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(s->f4 + 0xc, 4);
    if (*(u32 *)(s->f4 + 0xc) == 0) {
        return 3;
    }
    func_ov013_02136030(0x10, a);
    r = func_ov013_021360a0(0x10, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}
