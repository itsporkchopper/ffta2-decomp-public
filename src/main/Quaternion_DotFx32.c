#include "types.h"
#pragma opt_propagation off
typedef struct { s32 x, y, z, w; } V4;
#define FM(x, y) ((s32)(((s64)(x) * (y) + 0x800) >> 12))
s32 Quaternion_DotFx32(V4 *left, V4 *right) {
    s32 yProduct = FM(left->y, right->y);
    s32 xProduct = FM(left->x, right->x);
    s32 zProduct = FM(left->z, right->z);
    s32 wProduct = FM(left->w, right->w);
    return wProduct + (zProduct + (xProduct + yProduct));
}
