#include "types.h"

typedef struct { s32 m[16]; } M44;

#define T(j) ((s64)a0 * b->m[(j)] + (s64)a1 * b->m[4 + (j)] + (s64)a2 * b->m[8 + (j)] + (s64)a3 * b->m[12 + (j)])
#define O(i, j) dst->m[(i) * 4 + (j)] = (s32)(T(j) >> 12)
#define LOAD(i) a0 = a->m[(i) * 4]; a1 = a->m[(i) * 4 + 1]; a2 = a->m[(i) * 4 + 2]; a3 = a->m[(i) * 4 + 3]
#define TB(j) ((s64)a0 * c0 + (s64)a1 * c1 + (s64)a2 * c2 + (s64)a3 * c3)
#define OB(i, j) dst->m[(i) * 4 + (j)] = (s32)(TB(j) >> 12)
#define COL(j) c0 = b->m[(j)]; c1 = b->m[4 + (j)]; c2 = b->m[8 + (j)]; c3 = b->m[12 + (j)]

void MTX_Concat44(M44 *a, M44 *b, M44 *r)
{
    M44 tmp;
    M44 *dst;
    s32 a0, a1, a2, a3;
    s32 c0, c1, c2, c3;

    dst = (r == b) ? &tmp : r;
    LOAD(0);
    O(0, 0);
    O(0, 1);
    O(0, 3);
    COL(2);
    OB(0, 2);
    LOAD(1);
    OB(1, 2);
    O(1, 1);
    O(1, 3);
    COL(0);
    OB(1, 0);
    LOAD(2);
    OB(2, 0);
    O(2, 1);
    O(2, 3);
    COL(2);
    OB(2, 2);
    LOAD(3);
    OB(3, 2);
    O(3, 1);
    O(3, 0);
    O(3, 3);
    if (dst == &tmp) {
        *r = tmp;
    }
}
