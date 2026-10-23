#include "types.h"
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 pad[0x10];
    s32 ax, ay, az;
    s32 bx, by, bz;
    s32 n;
    s32 m;
} O;
extern const V3 data_02119b80;
extern void func_02043f20(O *o, s32 *a, V3 *b, s32 *c);
void func_02043f70(O *o, V3 *p, V3 *q, s32 n, s32 m) {
    V3 up = data_02119b80;
    o->ax = p->x; o->ay = p->y; o->az = p->z;
    o->bx = q->x; o->by = q->y; o->bz = q->z;
    func_02043f20(o, &o->bx, &up, &o->ax);
    o->n = n;
    o->m = m;
}
