#include "types.h"
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 pad[0x10];
    s32 ax, ay, az;
    s32 bx, by, bz;
    s32 n;
    s32 m;
} O;
extern const V3 gQuaternionLookAtUpVector;
extern void Quaternion_FromLookAtFx32(O *o, s32 *a, V3 *b, s32 *c);
void Quaternion_InitializeLookAtInterpolation(O *o, V3 *p, V3 *q, s32 n, s32 m) {
    V3 up = gQuaternionLookAtUpVector;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    a = p->x;
    c = p->z;
    b = p->y;
    o->ax = a;
    o->ay = b;
    o->az = c;
    d = q->x;
    e = q->y;
    f = q->z;
    o->bx = d;
    o->by = e;
    o->bz = f;
    Quaternion_FromLookAtFx32(o, &o->bx, &up, &o->ax);
    o->n = n;
    o->m = m;
}
