#include "types.h"
typedef struct { s32 a, b, c, d; } V4;
static inline s32 fm(s32 x, s32 y) { return (s32)(((s64)x * y + 0x800) >> 12); }
s32 func_02043b90(V4 *p, V4 *q) {
    return fm(p->a, q->a) + fm(p->b, q->b) + fm(p->c, q->c) + fm(p->d, q->d);
}
