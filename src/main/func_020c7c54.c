#include "types.h"
extern s32 func_020c3d00(void *o, u32 a, u32 b);
extern u32 func_020c3ce4(void *o, s32 i);
extern u32 func_020b5424(u32 id, u32 k);
extern u32 func_0201eb88(u32 a);
extern s32 func_020475bc(s32 a, s32 b);
s32 func_020c7c54(u32 *o)
{
    s32 i;
    s32 n;
    u32 c;
    u32 ax, ay, bx, by;
    n = func_020c3d00(o, 2, 0);
    if (n == 0) return func_0201eb88(0) & 3;
    i = 0;
    goto cd;
b:
    c = func_020c3ce4(o, i);
    if (o[0] == c) goto nx;
    ax = func_020b5424(o[0], 0x2e) & 0xff;
    ay = func_020b5424(o[0], 0x2f) & 0xff;
    bx = func_020b5424(c, 0x2e) & 0xff;
    by = func_020b5424(c, 0x2f) & 0xff;
    return func_020475bc((s8)(bx - ax), (s8)(by - ay));
nx:
    i++;
cd:
    if (i < n) goto b;
    return func_0201eb88(0) & 3;
}
