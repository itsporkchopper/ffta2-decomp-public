#include "types.h"

extern void func_02000dc0(const s32 *src, s32 *dst, s32 x, s32 y, s32 z);

void MTX_ScaleApply43(const s32 *src, s32 *dst, s32 x, s32 y, s32 z) {
    func_02000dc0(src, dst, x, y, z);
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
}
