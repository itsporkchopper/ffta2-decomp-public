#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { s32 a, b, c, d; } V4;
typedef struct {
    u8 p0[8];
    u32 f8;
    u8 pc[4];
    u8 *g;
    u8 p14[0x14];
    u32 f28;
    u8 p2c[0x14];
    u8 f40[0x10];
    V4 f50;
    V4 f60;
    u8 p70[0x1f8 - 0x70];
    V4 v;
    u8 p208[4];
    s32 f20c;
    s16 d[8];
    u8 p220[8];
    s16 A[0x80];
    s16 B[0x80];
    s16 C[0x20];
    s16 D[0x20];
} T;
extern void Curve_EvaluateVector(V4 *, void *, u32);
extern void Vec3_AddTo(void *, void *);
extern void Mtx_SetCurrent(u32);
extern void Mtx_TransformPoint(void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, u32);
extern void EfxNode_ProcessActivationSlots(u32, void *);
void EfxElement_UpdatePositionHistoryAndChannels(T *a)
{
    V4 t;
    V4 *d;
    s32 i;
    u8 *g;
    s16 h0;
    s16 h1;
    g = a->g;
    Curve_EvaluateVector(&t, g + 0x50, a->f28);
    d = &a->v;
    *d = t;
    Vec3_AddTo(d, a->f40);
    if (a->f8 != 0) {
        Mtx_SetCurrent(a->f8);
        Mtx_TransformPoint(d, d);
    }
    a->f60 = a->f50;
    a->f50 = a->v;
    i = 0x7f;
    goto c1;
b1: a->A[i] = a->A[i - 1];
    a->B[i] = a->B[i - 1];
    i--;
c1: if (i > 0) goto b1;
    h0 = a->v.a * 100 / 4096;
    h1 = a->v.b * 100 / 4096;
    a->A[0] = h0 << 5;
    a->B[0] = h1 << 5;
    a->C[0] = a->A[0];
    a->D[0] = a->B[0];
    i = 1;
    goto c2;
b2: if (i * g[0x2b9] >= 0x80) {
        a->C[i] = a->A[0x7f];
        a->D[i] = a->B[0x7f];
    } else {
        a->C[i] = a->A[i * g[0x2b9]];
        a->D[i] = a->B[i * g[0x2b9]];
    }
    i++;
c2: if (i < g[0x2b8]) goto b2;
    a->f20c = Curve_EvaluateLinearIntegerChannel(g + 0xc8, a->f28);
    i = 0;
    goto c3;
b3: a->d[i] = Curve_EvaluateLinearIntegerChannel(g + 0xd8 + i * 16, a->f28) << 5;
    i++;
c3: if (i < 3) goto b3;
    EfxNode_ProcessActivationSlots(2, a);
}
