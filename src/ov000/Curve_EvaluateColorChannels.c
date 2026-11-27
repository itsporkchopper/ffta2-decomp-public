#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { s32 key; s32 val; } Pt;
typedef struct {
    Pt *tab[2];
    u16 lim[2];
    u8 cnt[2];
    u16 lo : 4;
    u16 mode : 4;
    u16 rest : 8;
} Obj;
typedef struct {
    Obj o[4];
    u8 f0 : 1;
    u8 f1 : 1;
} Grp;
typedef struct { u8 a, b, c, d; } Out;

extern s32 Curve_EvaluateLinearTrack(Obj *, s32, s32);
extern s32 Curve_ApplyIntegerRandomVariation(Obj *, s32, s32);
extern s32 Curve_ApplyIntegerSampledVariation(Obj *, s32, s32, s32);
extern s32 Curve_EvaluateLinearIntegerChannel(Obj *, s32);
extern s32 Rand_NextBelowForEffects(s32);

#define G0(o, v) \
    if ((o)->cnt[0] == 0) { \
        v = 0; \
    } else if ((o)->cnt[0] == 1) { \
        v = (o)->tab[0][0].val; \
    } else { \
        v = Curve_EvaluateLinearTrack((o), x, 0); \
    }
#define G1(o, v) \
    if ((o)->cnt[1] == 0) { \
        v = 0; \
    } else if ((o)->cnt[1] == 1) { \
        v = (o)->tab[1][0].val; \
    } else { \
        v = Curve_EvaluateLinearTrack((o), x, 1); \
    }

u32 Curve_EvaluateColorChannels(Grp *g, s32 x)
{
    Out out;
    s32 r4, r5, r6, r7, r8, r0;
    if (g->f0 || g->f1) {
        if (g->f0 && g->f1) {
            G0(&g->o[0], r6)
            G1(&g->o[0], r7)
            r6 = Curve_ApplyIntegerRandomVariation(&g->o[0], r6, r7);
            r4 = r6;
            r5 = r6;
        } else if (g->f0) {
            G0(&g->o[0], r6)
            G1(&g->o[0], r7)
            r5 = Curve_ApplyIntegerRandomVariation(&g->o[0], r6, r7);
            G1(&g->o[1], r7)
            r4 = Curve_ApplyIntegerRandomVariation(&g->o[1], r6, r7);
            G1(&g->o[2], r7)
            r6 = Curve_ApplyIntegerRandomVariation(&g->o[2], r6, r7);
        } else {
            G1(&g->o[0], r7)
            if (r7 == 0) r8 = 0; else r8 = Rand_NextBelowForEffects(r7);
            G0(&g->o[0], r6)
            r5 = Curve_ApplyIntegerSampledVariation(&g->o[0], r6, r7, r8);
            G0(&g->o[1], r6)
            r4 = Curve_ApplyIntegerSampledVariation(&g->o[0], r6, r7, r8);
            G0(&g->o[2], r6)
            r6 = Curve_ApplyIntegerSampledVariation(&g->o[0], r6, r7, r8);
        }
        r0 = Curve_EvaluateLinearIntegerChannel(&g->o[3], x);
    } else {
        r5 = Curve_EvaluateLinearIntegerChannel(&g->o[0], x);
        r4 = Curve_EvaluateLinearIntegerChannel(&g->o[1], x);
        r6 = Curve_EvaluateLinearIntegerChannel(&g->o[2], x);
        r0 = Curve_EvaluateLinearIntegerChannel(&g->o[3], x);
    }
    if (r5 > 0x1f) r5 = 0x1f;
    if (r4 > 0x1f) r4 = 0x1f;
    if (r6 > 0x1f) r6 = 0x1f;
    if (r0 > 0x1f) r0 = 0x1f;
    out.a = r5;
    out.b = r4;
    out.c = r6;
    out.d = r0;
    return *(u32 *)&out;
}
