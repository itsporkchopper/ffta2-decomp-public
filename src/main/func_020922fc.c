#include "types.h"
extern s32 func_02092234(s16 *, s16 *, s16 *, s32, u8);
extern void func_02091fe4(s16 *, s16 *, s16 *, s16, s16, s16);
s32 func_020922fc(s16 *a, s16 *b, s16 *c, s32 d, u8 g)
{
    s16 x, y, z;
    s32 r = func_02092234(&x, &y, &z, d, g);
    func_02091fe4(a, b, c, x, y, z);
    return r;
}
