#pragma opt_lifetimes off
#include "types.h"
typedef struct N {
    struct N *f0;
    struct N *f4;
    u8 pad8[8];
    u32 f10;
    u32 f14;
    u8 pad18[2];
    u8 pad1a : 4;
    u8 flag : 1;
} N;
extern s32 Battle_FindPositionOverrideOriginalUnit(u32 a, u32 b);
extern u32 Battle_FindPositionOverrideReplacementUnit(u32 a, u32 b);
u32 Battle_ResolveResultNodeIterationUnit(N *a, N *b, u32 c)
{
    u32 v;
    u32 r;
    if (b->flag) return 0;
    goto cond;
body:
    if (a->flag) return 0;
    a = a->f4;
cond:
    if (a != 0) goto body;
    v = b->f10;
    if (Battle_FindPositionOverrideOriginalUnit(c, v) != 0) return v;
    if (b->f14 != 0) {
        if (Battle_FindPositionOverrideReplacementUnit(c, b->f14) != 0) return 0;
        return b->f14;
    }
    if ((r = Battle_FindPositionOverrideReplacementUnit(c, v)) != 0) {
        a = b->f0;
        goto c1;
    l1:
        if (a->f10 == r) return 0;
        a = a->f0;
    c1:
        if (a != 0) goto l1;
        a = b->f4;
        goto c2;
    l2:
        if (a->f10 == r) return 0;
        a = a->f4;
    c2:
        if (a != 0) goto l2;
        return r;
    }
    return b->f10;
}
