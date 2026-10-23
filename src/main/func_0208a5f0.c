#include "types.h"

typedef struct { s16 a, b, c; } V3;

extern void func_02092234(s16 *, s16 *, s16 *, s32, s32);
extern void func_02091fe4(s32, s32, s16 *, s32, s32, s32);
extern s32 func_0208fb5c(V3 *);

void func_0208a5f0(s32 a, s32 b, s16 *c, s32 d, u8 e)
{
    s16 x, y, z;
    V3 v;
    func_02092234(&x, &y, &z, d, e);
    v.a = x;
    v.b = y;
    v.c = z;
    func_02091fe4(a, b, c, x, y, z);
    if (c == 0) return;
    *c += func_0208fb5c(&v);
}
