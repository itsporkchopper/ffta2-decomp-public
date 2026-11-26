#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off
typedef struct { s32 a; s32 b; } P;
typedef struct { u8 pad0[0x10]; u8 *d; u8 pad1[0x24c - 0x14]; P p[2]; } O;
extern s32 EfxElement_InitializeCommonState(O *o, void *a, s32 b);
extern void EfxElement_RefreshTransformedPosition(O *o);
extern s32 Rand_NextBelow(s32 a);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 EfxElement_InitializeRandomizedState(O *o, void *a, s32 b)
{
    u8 *pb;
    s32 z1;
    u8 *pa;
    s32 i;
    s32 off;
    if (EfxElement_InitializeCommonState(o, a, b) == 0) return 0;
    EfxElement_RefreshTransformedPosition(o);
    pa = o->d + 0x298;
    i = 0;
    pb = o->d + 0x29c;
    z1 = 0;
    goto cond;
body:
    {
        off = i * 0xd8;
        if (*(s32 *)(pa + off) == 0) o->p[i].a = z1;
        else o->p[i].a = Rand_NextBelow(*(s32 *)(pa + off));
        if (*(s32 *)(pb + off) == 0) o->p[i].b = 0;
        else o->p[i].b = Rand_NextBelow(*(s32 *)(pb + off));
    }
    i++;
cond:
    if (i < 2) {
        z1 = 0;
        goto body;
    }
    return 1;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
