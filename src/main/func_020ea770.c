#include "types.h"

extern void func_020850f8(s32 a, s32 *b, s32 *c);
extern s32 func_02085498(s32 a, s32 b);
extern void func_020ea634(void *a, void *b, s32 c, s32 d, s32 e, s32 f);

void func_020ea770(void *a, void *b, s32 c, s32 d)
{
    s32 x;
    s32 y;
    s32 z;
    func_020850f8(c, &x, &y);
    z = func_02085498(c, y);
    func_020ea634(a, b, x, y, d, z);
}
