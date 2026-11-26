#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 pad[0x10];
} Cv;

typedef struct {
    Cv c[3];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 2;
    u8 b31;
    u8 b32;
} O;

typedef struct {
    s32 v[4];
} V4;

extern s32 Curve_EvaluateTrack(void *, s32, s32);
extern s32 Curve_ApplyRandomVariation(void *, s32, s32);
extern s32 Curve_ApplySampledVariation(void *, s32, s32, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern s32 Rand_NextBelow(s32);

V4 Curve_EvaluateVector(O *o, s32 arg)
{
    V4 r;
    s32 a, b, k;

    if (o->f2 == 0) {
        r.v[0] = r.v[1] = r.v[2] = 0;
        return r;
    }
    if (o->f2 == 1) {
        r.v[0] = r.v[1] = r.v[2] = 0x1000;
        return r;
    }
    if (o->f0 != 0 || o->f1 != 0) {
        if (o->f0 != 0 && o->f1 != 0 && o->b31 == 0 && o->b32 == 0) {
            a = Curve_EvaluateTrack(o, arg, 0);
            b = Curve_EvaluateTrack(o, arg, 1);
            r.v[0] = r.v[1] = r.v[2] = Curve_ApplyRandomVariation(o, a, b);
            goto done;
        }
        if (o->f0 != 0) {
            switch (o->b31) {
            case 0:
                r.v[0] = r.v[1] = r.v[2] = Curve_EvaluateTrack(o, arg, 0);
                break;
            case 1:
                r.v[0] = r.v[1] = Curve_EvaluateTrack(o, arg, 0);
                r.v[2] = Curve_EvaluateTrack(&o->c[2], arg, 0);
                break;
            case 2:
                r.v[0] = r.v[2] = Curve_EvaluateTrack(o, arg, 0);
                r.v[1] = Curve_EvaluateTrack(&o->c[1], arg, 0);
                break;
            case 3:
                r.v[1] = r.v[2] = Curve_EvaluateTrack(&o->c[1], arg, 0);
                r.v[0] = Curve_EvaluateTrack(o, arg, 0);
                break;
            }
        } else {
            r.v[0] = Curve_EvaluateTrack(o, arg, 0);
            r.v[1] = Curve_EvaluateTrack(&o->c[1], arg, 0);
            r.v[2] = Curve_EvaluateTrack(&o->c[2], arg, 0);
        }
        if (o->f1 != 0) {
            switch (o->b32) {
            case 0:
                a = Curve_EvaluateTrack(o, arg, 1);
                if (a == 0) arg = 0; else arg = Rand_NextBelow(a);
                r.v[0] = Curve_ApplySampledVariation(o, r.v[0], a, arg);
                r.v[1] = Curve_ApplySampledVariation(o, r.v[1], a, arg);
                r.v[2] = Curve_ApplySampledVariation(o, r.v[2], a, arg);
                break;
            case 1:
                a = Curve_EvaluateTrack(o, arg, 1);
                if (a == 0) k = 0; else k = Rand_NextBelow(a);
                r.v[0] = Curve_ApplySampledVariation(o, r.v[0], a, k);
                r.v[1] = Curve_ApplySampledVariation(o, r.v[1], a, k);
                a = Curve_EvaluateTrack(&o->c[2], arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                r.v[2] = Curve_ApplyRandomVariation(&o->c[2], r.v[2], a);
                break;
            case 2:
                a = Curve_EvaluateTrack(o, arg, 1);
                if (a == 0) k = 0; else k = Rand_NextBelow(a);
                r.v[0] = Curve_ApplySampledVariation(o, r.v[0], a, k);
                r.v[2] = Curve_ApplySampledVariation(o, r.v[2], a, k);
                a = Curve_EvaluateTrack(&o->c[1], arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                r.v[1] = Curve_ApplyRandomVariation(&o->c[1], r.v[1], a);
                break;
            case 3:
                a = Curve_EvaluateTrack(&o->c[1], arg, 1);
                if (a == 0) k = 0; else k = Rand_NextBelow(a);
                r.v[1] = Curve_ApplySampledVariation(&o->c[1], r.v[1], a, k);
                r.v[2] = Curve_ApplySampledVariation(&o->c[1], r.v[2], a, k);
                a = Curve_EvaluateTrack(o, arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                r.v[0] = Curve_ApplyRandomVariation(o, r.v[0], a);
                break;
            }
        } else {
            r.v[0] = Curve_ApplyRandomVariation(o, r.v[0], Curve_EvaluateTrack(o, arg, 1));
            r.v[1] = Curve_ApplyRandomVariation(&o->c[1], r.v[1], Curve_EvaluateTrack(&o->c[1], arg, 1));
            r.v[2] = Curve_ApplyRandomVariation(&o->c[2], r.v[2], Curve_EvaluateTrack(&o->c[2], arg, 1));
        }
    done:;
    } else {
        r.v[0] = Curve_EvaluateChannel(&o->c[0], arg);
        r.v[1] = Curve_EvaluateChannel(&o->c[1], arg);
        r.v[2] = Curve_EvaluateChannel(&o->c[2], arg);
    }
    return r;
}
