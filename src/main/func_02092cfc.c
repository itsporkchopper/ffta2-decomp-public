#include "types.h"
typedef struct { u16 h0; u8 b2; u8 b3; u16 h4; } A;
typedef struct { u8 pad[6]; u16 h6; } B;
extern s32 func_02011d18();
#pragma opt_lifetimes off
BOOL func_02092cfc(A *a, B *b, s32 flag, s32 x, s32 y, s32 n, s16 *p0, s32 s3, s32 s4)
{
    s32 h;
    s16 *p;
    s32 t;
    s32 e;
    s32 v;
    h = a->h0;
    p = p0;
    if (h == 0xffff) goto one;
    if (n > h) return 0;
    if (n != h) goto one;
    h = func_02011d18(x - a->b2);
    h += func_02011d18(y - a->b3);
    t = func_02011d18(p[0]);
    e = t + func_02011d18(p[1]);
    if (h < e) return 0;
    if (h != e) goto one;
    h = a->h4;
    v = b->h6 + func_02011d18(s3 - s4);
    if (flag != 0) v += 0x40;
    if (h <= v) return 0;
one:
    return 1;
}
