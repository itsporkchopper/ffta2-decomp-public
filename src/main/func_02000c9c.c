#include "types.h"

typedef struct {
    s32 m[4];
} M22;

void func_02000c9c(const M22 *a, const M22 *b, M22 *ab) {
    M22 t;
    M22 *d;
    s32 x1, x0;

    if (ab == b) {
        d = &t;
    } else {
        d = ab;
    }
    x1 = a->m[1];
    x0 = a->m[0];
    d->m[0] = ((s64)x0 * b->m[0] + (s64)x1 * b->m[2]) >> 12;
    d->m[1] = ((s64)x0 * b->m[1] + (s64)x1 * b->m[3]) >> 12;
    x1 = a->m[3];
    x0 = a->m[2];
    d->m[2] = ((s64)x0 * b->m[0] + (s64)x1 * b->m[2]) >> 12;
    d->m[3] = ((s64)x0 * b->m[1] + (s64)x1 * b->m[3]) >> 12;
    if (d == &t) {
        *ab = t;
    }
}
