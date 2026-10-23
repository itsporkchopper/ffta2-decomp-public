#include "types.h"

extern void func_0206e018(s32 a, u8 *p, u8 *q);
extern s32 func_020edd7c(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h);

s32 func_020ed700(s32 a, s32 b, s32 c, s32 d)
{
    u8 buf[4];
    u8 *p = buf;

    func_0206e018(a, &p[1], &p[0]);
    func_0206e018(b, &p[3], &p[2]);
    return func_020edd7c(a, b, p[1], p[0], p[3], p[2], c, d);
}
