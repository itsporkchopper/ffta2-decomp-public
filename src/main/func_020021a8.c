#include "types.h"

typedef struct { s32 m[16]; } M;

#define T(j) ((s64)a0 * b->m[(j)] + (s64)a1 * b->m[4 + (j)] + (s64)a2 * b->m[8 + (j)] + (s64)a3 * b->m[12 + (j)])
#define O(i, j) dst->m[(i) * 4 + (j)] = (s32)(T(j) >> 12)
#define LOAD(i) a0 = a->m[(i) * 4]; a1 = a->m[(i) * 4 + 1]; a2 = a->m[(i) * 4 + 2]; a3 = a->m[(i) * 4 + 3]

void func_020021a8(const M *a, const M *b, M *r)
{
    M tmp;
    M *dst;
    s32 a0, a1, a2, a3;

    dst = (r == b) ? &tmp : r;
    LOAD(0);
    O(0, 0);
    O(0, 1);
    O(0, 3);
    O(0, 2);
    LOAD(1);
    O(1, 2);
    O(1, 1);
    O(1, 3);
    O(1, 0);
    LOAD(2);
    O(2, 0);
    O(2, 1);
    O(2, 3);
    O(2, 2);
    LOAD(3);
    O(3, 2);
    O(3, 1);
    O(3, 0);
    O(3, 3);
    if (dst == &tmp) {
        *r = tmp;
    }
}
