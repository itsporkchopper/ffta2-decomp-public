#include "types.h"
extern void func_02092234(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
u32 func_02048f74(u32 a, u32 b, u32 c, u32 d)
{
    s16 p[6];
    s32 r;
    func_02092234(&p[5], &p[4], &p[3], a, b);
    func_02092234(&p[2], &p[1], &p[0], c, d);
    r = p[1] - p[4];
    if (r > 0x10) return 0;
    if (r < -0x10) return 2;
    return 1;
}
