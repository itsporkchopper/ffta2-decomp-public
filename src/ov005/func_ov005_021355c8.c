#include "types.h"

typedef struct { s16 a; s16 b; s16 c; s8 d; u8 e; } L;
typedef struct { s16 x; s16 y; s8 z; u8 pad; s16 w; s32 off; s32 pad2; u8 data[1]; } O;

extern s32 func_020a4120(L *, void *, s32, s32);
extern u8 func_020a3828(s32, void *, s32);

s32 func_ov005_021355c8(O *o, s32 unused, u8 *out, s32 arg)
{
    L l;
    s32 r;
    u8 *dp;
    s32 off;
    l.a = 0;
    l.b = o->x;
    l.c = o->y;
    dp = o->data;
    l.d = o->z;
    l.e = 1;
    off = o->off;
    r = func_020a4120(&l, dp, arg, 3);
    *out = func_020a3828(r, dp + off, o->w);
    return r;
}
