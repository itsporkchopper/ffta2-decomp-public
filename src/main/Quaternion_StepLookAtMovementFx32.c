#include "types.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 w[4]; } B16;
typedef struct { s32 m[12]; } M43;
typedef struct {
    u8 pad[0x10];
    V3 a;
    V3 b;
    s32 n;
    s32 m;
} O;
extern const V3 gQuaternionLookAtMovementUpVector;
extern const V3 gQuaternionLookAtMovementNegativeZVector;
extern void Quaternion_FromLookAtFx32(B16 *out, V3 *a, V3 *b, V3 *c);
extern void Quaternion_InterpolateFx32(O *o, B16 *b, O *o2, s32 n);
extern void Quaternion_ToMatrix43Fx32(M43 *m, O *o);
extern void MTX_MultVec43(V3 *v, M43 *m, V3 *out);
extern void VEC_MultAdd(s32 k, V3 *a, V3 *b, V3 *r);
extern void VEC_Subtract(V3 *a, V3 *b, V3 *r);
extern s32 VEC_Mag(V3 *v);
BOOL Quaternion_StepLookAtMovementFx32(O *o, s32 lim) {
    B16 t;
    M43 mat;
    V3 up = gQuaternionLookAtMovementUpVector;
    V3 v = gQuaternionLookAtMovementNegativeZVector;
    V3 d;
    Quaternion_FromLookAtFx32(&t, &o->b, &up, &o->a);
    Quaternion_InterpolateFx32(o, &t, o, o->n);
    Quaternion_ToMatrix43Fx32(&mat, o);
    MTX_MultVec43(&v, &mat, &d);
    VEC_MultAdd(o->m, &d, &o->b, &o->b);
    VEC_Subtract(&o->a, &o->b, &d);
    return VEC_Mag(&d) < lim;
}
