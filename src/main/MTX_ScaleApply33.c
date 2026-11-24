#include "types.h"

void MTX_ScaleApply33(const s32 *src, s32 *dst, s32 x, s32 y, s32 z) {
    dst[0] = ((s64)x * src[0]) >> 12;
    dst[1] = ((s64)x * src[1]) >> 12;
    dst[2] = ((s64)x * src[2]) >> 12;
    dst[3] = ((s64)y * src[3]) >> 12;
    dst[4] = ((s64)y * src[4]) >> 12;
    dst[5] = ((s64)y * src[5]) >> 12;
    dst[6] = ((s64)z * src[6]) >> 12;
    dst[7] = ((s64)z * src[7]) >> 12;
    dst[8] = ((s64)z * src[8]) >> 12;
}
