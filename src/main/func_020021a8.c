#include "types.h"

typedef struct {
    s32 _00, _01, _02, _03;
    s32 _10, _11, _12, _13;
    s32 _20, _21, _22, _23;
    s32 _30, _31, _32, _33;
} M;

#define T(i, j) ((s64)a##i##0 * b->_0##j + (s64)a##i##1 * b->_1##j + (s64)a##i##2 * b->_2##j + (s64)a##i##3 * b->_3##j)
#define O(i, j) dst->_##i##j = (s32)(T(i, j) >> 12)
#define LOAD(i) a##i##0 = a->_##i##0; a##i##1 = a->_##i##1; a##i##2 = a->_##i##2; a##i##3 = a->_##i##3

void func_020021a8(M *a, M *b, M *r)
{
    M tmp;
    M *dst;
    s32 a00, a01, a02, a03;
    s32 a10, a11, a12, a13;
    s32 a20, a21, a22, a23;
    s32 a30, a31, a32, a33;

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
