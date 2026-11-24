#include "types.h"

extern void MI_Copy36B(const s32 *src, s32 *dst);

void MTX_TransApply43(const s32 *src, s32 *dst, s32 x, s32 y, s32 z) {
    if (src != dst) {
        MI_Copy36B(src, dst);
    }
    dst[9] = src[9] + (s32)(((s64)x * src[0] + (s64)y * src[3] + (s64)z * src[6]) >> 12);
    dst[10] = src[10] + (s32)(((s64)x * src[1] + (s64)y * src[4] + (s64)z * src[7]) >> 12);
    dst[11] = src[11] + (s32)(((s64)x * src[2] + (s64)y * src[5] + (s64)z * src[8]) >> 12);
}
