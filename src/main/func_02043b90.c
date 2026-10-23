#include "types.h"
typedef struct { s32 a, b, c, d; } V4;
#define FM(x, y) ((s32)(((s64)(x) * (y) + 0x800) >> 12))
s32 func_02043b90(V4 *p, V4 *q) {
    s32 s = FM(p->b, q->b); s += FM(p->a, q->a); s += FM(p->c, q->c); s += FM(p->d, q->d); return s;
}
