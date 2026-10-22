#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } S;

extern s32 func_ov013_02135db0(s32 a, s32 b);
extern void func_ov013_02136030(s32 a, s32 b);
extern S *func_ov013_021361bc(void);
extern s32 func_ov013_021360a0(s32 a, s32 b, u32 c, u32 d, u32 e);

s32 func_ov013_02136bc8(s32 a, s32 b, s32 c)
{
    S *s;
    s32 r;

    r = func_ov013_02135db0(a, c);
    if (r != 0) {
        return r;
    }
    func_ov013_02136030(0, b);
    s = func_ov013_021361bc();
    r = func_ov013_021360a0(0, 3, s->f0, s->f4, s->f10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
