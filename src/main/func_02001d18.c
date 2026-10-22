#include "types.h"

typedef struct {
    s32 x, y, z;
} Vec;

void func_02001d18(const Vec *v, const s32 *m, Vec *out) {
    s32 x = v->x;
    s32 y = v->y;
    s32 z = v->z;
    out->x = ((s64)x * m[0] + (s64)y * m[3] + (s64)z * m[6]) >> 12;
    out->x += m[9];
    out->y = ((s64)x * m[1] + (s64)y * m[4] + (s64)z * m[7]) >> 12;
    out->y += m[10];
    out->z = ((s64)x * m[2] + (s64)y * m[5] + (s64)z * m[8]) >> 12;
    out->z += m[11];
}
