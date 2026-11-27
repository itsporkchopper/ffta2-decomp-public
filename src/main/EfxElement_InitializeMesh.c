#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 a; s32 b; } P;
typedef struct { u8 pad[0x4d0]; u8 pad4 : 4; u8 b4 : 1; u8 f4d1; } X;
typedef struct { u8 pad0[0x10]; u8 *d; u8 pad1[0x250 - 0x14]; s32 f250; P p[2]; } O;
extern s32 EfxElement_InitializeCommonState(O *o, void *a, s32 b);
extern void EfxElement_UpdateMeshCurvesAndTransform(O *o);
extern s32 Rand_NextBelow(s32 a);
extern s32 Rand_NextBelowForEffects(s32 n);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 EfxElement_InitializeMesh(O *o, void *a, s32 b)
{
    u8 *pb;
    s32 z1;
    u8 *pa;
    u8 *d;
    s32 i;
    s32 off;
    if (EfxElement_InitializeCommonState(o, a, b) == 0) return 0;
    EfxElement_UpdateMeshCurvesAndTransform(o);
    d = o->d;
    pa = d + 0x1fc;
    pb = d + 0x200;
    i = 0;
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
    if (((X *)d)->b4) {
        if (((X *)d)->f4d1 <= 1) {
            o->f250 = 0;
        } else {
            o->f250 = Rand_NextBelowForEffects(((X *)d)->f4d1);
            if (*(s32 *)(d + 0x4e0 + o->f250 * 4) == 0) {
                i = 0;
                goto c2;
b2:
                if (*(s32 *)(d + 0x4e0 + i * 4) != 0) {
                    o->f250 = i;
                    return 1;
                }
                i++;
c2:
                if (i < 0x20) goto b2;
                o->f250 = 0;
            }
        }
    }
    return 1;
}
#pragma opt_strength_reduction reset
