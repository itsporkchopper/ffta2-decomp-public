#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct K { u8 pad[0x9f]; u8 b9f; u8 pad2[2]; u16 ha2; u16 ha4; } K;
typedef struct O {
    u8 pad0[0x80];
    V v80;
    V v90;
    u8 pada0[0x10];
    V vb0;
    V vc0;
    s32 d0;
    s32 d4;
    s32 d8;
    u8 padc[4];
    K *e0;
    u8 pade4[8];
    s32 fec;
    s32 ff0;
    u8 padf4[5];
    u8 f9 : 1;
} O;
extern void Curve_EvaluateVector(V *out, void *k, s32 n);

u32 func_020286b0(O *self, s32 delta)
{
    V d;
    V c;
    V b;
    V a;
    K *k;
    s32 t;
    s32 h;
    self->fec = (self->fec + delta) & 0x7fffffff;
    self->ff0 = self->fec >> 12;
    self->ff0 -= self->e0->ha2;
    k = self->e0;
    if (k->ha4 != 0) {
        if ((u32)self->ff0 > k->ha4) return 0;
    }
    if (k->b9f != 0) {
        Curve_EvaluateVector(&d, k, self->ff0);
        if (self->ff0 != 0) {
            if (d.x == self->v80.x && d.y == self->v80.y && d.z == self->v80.z) {
            } else {
                self->vc0 = self->v80;
                self->v80 = d;
            }
        } else {
            self->v80 = d;
            self->vc0 = d;
            self->d0 = 0;
            self->d4 = 0x1000;
            self->d8 = 0;
        }
    } else {
        Curve_EvaluateVector(&c, k, self->ff0);
        self->v80 = c;
    }
    Curve_EvaluateVector(&b, (u8 *)self->e0 + 0x34, self->ff0);
    self->v90 = b;
    Curve_EvaluateVector(&a, (u8 *)self->e0 + 0x68, self->ff0);
    self->vb0 = a;
    self->f9 = 1;
    return 1;
}
